/******************************************************************************
 *
 * Project:  OpenCPN
 * Purpose:  A.T.T. Calculation Plugin
 * Author:   Pavel Saviankou
 *
 ***************************************************************************
 *   Copyright (C) 2016 by Pavel Saviankou                                    *
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 *   This program is distributed in the hope that it will be useful,       *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
 *   GNU General Public License for more details.                          *
 *                                                                         *
 *   You should have received a copy of the GNU General Public License     *
 *   along with this program; if not, write to the                         *
 *   Free Software Foundation, Inc.,                                       *
 *   51 Franklin Street, Fifth Floor, Boston, MA 02110-1301,  USA.         *
 ***************************************************************************
 */

#include "ATTPortFactory.h"
#include "ATTDirectoryLister.h"
#include <wx/file.h>
#include <wx/filename.h>
#include <wx/log.h>
#include "ocpn_plugin.h"

const wxString ATTPortFactory::pathStandardPort = _T("StP");
const wxString ATTPortFactory::pathSecondaryPort = _T("ScP");


ATTPortFactory::ATTPortFactory()
{
    s =wxFileName::GetPathSeparator();
    const wxString below = wxString("plugins") + s + "att_pi" + s + "data" + s;

    path_to = *GetpPrivateApplicationDataLocation();
    if ( !path_to.EndsWith( s ) )
        path_to += s;
    path_to += below;

    // Up to 0.1.20 the data was with the program, where most users cannot write
    copyOldData( *GetpSharedDataLocation() + below );
    Load();
}


ATTPortFactory::~ATTPortFactory()
{
}


long
ATTPortFactory::dayKey( const wxDateTime & date )
{
    return date.GetYear() * 10000L + (date.GetMonth() + 1) * 100L + date.GetDay();
}

long
ATTPortFactory::yearKey( const wxDateTime & date )
{
    return date.GetYear() * 10000L + 101L;
}


// Characters that can't be in a file name are written as %XX
wxString
ATTPortFactory::toFileName( const wxString & name )
{
    const wxString not_allowed( "/\\:*?\"<>|%" );
    wxString file;
    for ( size_t i = 0; i < name.length(); i++ )
    {
        const wxUniChar c = name[ i ];
        const bool at_end = i + 1 == name.length() && ( c == '.' || c == ' ' );
        if ( c.GetValue() < 32 || at_end || not_allowed.Find( c ) != wxNOT_FOUND )
            file << wxString::Format( "%%%02X", (unsigned int) c.GetValue() );
        else
            file << c;
    }
    return file;
}

wxString
ATTPortFactory::fromFileName( const wxString & file )
{
    wxString name;
    for ( size_t i = 0; i < file.length(); i++ )
    {
        unsigned long code;
        if ( file[ i ] == '%' && i + 2 < file.length() && wxIsxdigit( file[ i + 1 ] )
             && wxIsxdigit( file[ i + 2 ] ) && file.Mid( i + 1, 2 ).ToULong( &code, 16 ) )
        {
            name << wxUniChar( (unsigned int) code );
            i += 2;
        }
        else
            name << file[ i ];
    }
    return name;
}


bool
ATTPortFactory::hasSecondaryPort(const wxString& portname, const wxDateTime & date)
{
    ScPs::iterator port = ScPorts.find( portname );
    return port != ScPorts.end() && port->second.find( yearKey( date ) ) != port->second.end();
}

bool
ATTPortFactory::hasStandardPort(const wxString& portname, const wxDateTime & date)
{
    StPs::iterator port = StPorts.find( portname );
    return port != StPorts.end() && port->second.find( dayKey( date ) ) != port->second.end();
}


ATTSecondaryPort &
ATTPortFactory::getSecondaryPort(const wxString& portname, const wxDateTime & date)
{
    return ScPorts[ portname ][ yearKey( date ) ];
}

ATTStandardPort &
ATTPortFactory::getStandardPort(const wxString& portname, const wxDateTime & date)
{
    return StPorts[ portname ][ dayKey( date ) ];
}


bool
ATTPortFactory::saveStandardPort(const wxDateTime & date, const ATTStandardPort& port)
{
    if ( port.m_StPName.empty() )
        return false;
    StPorts[ port.m_StPName ][ dayKey( date ) ] = port;

    wxString dir = path_to;
    dir << pathStandardPort << s << date.GetYear() << s << (int) date.GetMonth() << s;
    char record[ sizeof(double) * ATTStandardPort::StPNentries ];
    port.toStream( record );
    return writeRecord( dir, port.m_StPName, wxDateTime( 1, date.GetMonth(), date.GetYear() ),
                        (date.GetDay() - 1) * port.getSize(), record, sizeof record );
}

bool
ATTPortFactory::saveSecondaryPort(const wxDateTime & date, const ATTSecondaryPort& port)
{
    if ( port.m_ScPName.empty() )
        return false;
    ScPorts[ port.m_ScPName ][ yearKey( date ) ] = port;

    wxString dir = path_to;
    dir << pathSecondaryPort << s << date.GetYear() << s;
    char record[ sizeof(double) * ATTSecondaryPort::ScPNentries ];
    port.toStream( record );
    return writeRecord( dir, port.m_ScPName, wxDateTime( 1, wxDateTime::Jan, date.GetYear() ),
                        0, record, sizeof record );
}


bool
ATTPortFactory::writeRecord( const wxString& dir, const wxString& name, const wxDateTime & first,
                             wxFileOffset pos, const char* record, size_t size ) const
{
    wxLogNull no_log; // the dialog tells the user
    if ( !wxFileName::Mkdir( dir, wxS_DIR_DEFAULT, wxPATH_MKDIR_FULL ) )
        return false;

    const wxString path = dir + toFileName( name );
    wxFile file;
    if ( !( wxFile::Exists( path ) ? file.Open( path, wxFile::read_write ) : file.Create( path ) ) )
        return false;

    const size_t stamp_size = sizeof(time_t);
    const time_t timestamp = first.GetTicks();
    return file.Write( &timestamp, stamp_size ) == stamp_size
        && file.Seek( (wxFileOffset) stamp_size + pos ) != wxInvalidOffset
        && file.Write( record, size ) == size
        && file.Close();
}


wxArrayString
ATTPortFactory::getStandardPorts(const  wxDateTime & date) const
{
    wxArrayString stp;
    for ( StPs::const_iterator port = StPorts.begin(); port != StPorts.end(); ++port)
    {
        if ( port->second.find( dayKey( date ) ) != port->second.end() )
            stp.Add( port->first );
    }
    stp.Sort();
    return stp;
}

wxArrayString
ATTPortFactory::getSecondaryPorts(const  wxDateTime & date) const
{
    wxArrayString scp;
    for ( ScPs::const_iterator port = ScPorts.begin(); port != ScPorts.end(); ++port)
    {
        if ( port->second.find( yearKey( date ) ) != port->second.end() )
            scp.Add( port->first );
    }
    scp.Sort();
    return scp;
}


wxArrayString
ATTPortFactory::listFiles( const wxString& dir ) const
{
    wxArrayString files;
    if ( wxDir::Exists( dir ) )
    {
        wxDir top( dir );
        ATTDirectoryLister lister( files );
        if ( top.IsOpened() )
            top.Traverse( lister );
    }
    return files;
}

void
ATTPortFactory::copyOldData( const wxString& old_path ) const
{
    if ( wxDir::Exists( path_to ) || !wxDir::Exists( old_path ) )
        return;

    wxLogNull no_log;
    const wxArrayString files = listFiles( old_path );
    for ( size_t i = 0; i < files.size(); i++ )
    {
        wxFileName to( files[ i ] );
        if ( to.MakeRelativeTo( old_path ) )
        {
            const wxFileName new_file( path_to + to.GetFullPath() );
            new_file.Mkdir( wxS_DIR_DEFAULT, wxPATH_MKDIR_FULL );
            wxCopyFile( files[ i ], new_file.GetFullPath(), false );
        }
    }
}


void
ATTPortFactory::Load()
{
    wxLogNull no_log;
    const wxArrayString stp_files = listFiles( path_to + pathStandardPort + s );
    for ( size_t i = 0; i < stp_files.size(); i++ )
        loadStandardPort( stp_files[ i ] );

    const wxArrayString scp_files = listFiles( path_to + pathSecondaryPort + s );
    for ( size_t i = 0; i < scp_files.size(); i++ )
        loadSecondaryPort( scp_files[ i ] );
}

void
ATTPortFactory::loadStandardPort( const wxString& path )
{
    const wxFileName fname( path );
    const wxArrayString dirs = fname.GetDirs();
    long year, month;
    if ( dirs.size() < 2 || !dirs[ dirs.size() - 2 ].ToLong( &year ) || !dirs.Last().ToLong( &month )
         || year < 1900 || year > 9999 || month < 0 || month > 11 )
        return;

    wxFile file( path );
    if ( !file.IsOpened() || file.Seek( sizeof(time_t) ) == wxInvalidOffset )
        return;

    const int days = wxDateTime::GetNumberOfDays( (wxDateTime::Month) month, (int) year );
    for ( int day = 1; day <= days; day++ )
    {
        char record[ sizeof(double) * ATTStandardPort::StPNentries ];
        if ( file.Read( record, sizeof record ) != (ssize_t) sizeof record )
            break;

        // A day that was never saved is a gap in the file
        bool gap = true;
        for ( size_t i = 0; i < sizeof record; i++ )
            gap = gap && record[ i ] == 0;
        if ( gap )
            continue;

        ATTStandardPort port;
        port.fromStream( record );
        port.m_StPName = fromFileName( fname.GetFullName() );
        StPorts[ port.m_StPName ][ year * 10000 + (month + 1) * 100 + day ] = port;
    }
}

void
ATTPortFactory::loadSecondaryPort( const wxString& path )
{
    const wxFileName fname( path );
    const wxArrayString dirs = fname.GetDirs();
    long year;
    if ( dirs.empty() || !dirs.Last().ToLong( &year ) || year < 1900 || year > 9999 )
        return;

    wxFile file( path );
    char record[ sizeof(double) * ATTSecondaryPort::ScPNentries ];
    if ( !file.IsOpened() || file.Seek( sizeof(time_t) ) == wxInvalidOffset
         || file.Read( record, sizeof record ) != (ssize_t) sizeof record )
        return;

    ATTSecondaryPort port;
    port.fromStream( record );
    port.m_ScPName = fromFileName( fname.GetFullName() );
    ScPorts[ port.m_ScPName ][ year * 10000 + 101 ] = port;
}
