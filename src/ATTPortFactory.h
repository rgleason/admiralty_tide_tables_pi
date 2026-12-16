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

#ifndef __ATT_PORT_FACTORY_H__
#define __ATT_PORT_FACTORY_H__


///////////////////////////////////////////////////////////////////////////
#include <wx/datetime.h>
#include <wx/hashmap.h>
#include <wx/arrstr.h>
#include <wx/filefn.h>

#include "ATTStandardPort.h"
#include "ATTSecondaryPort.h"
///////////////////////////////////////////////////////////////////////////////
/// Class ATTPortFactory 
///////////////////////////////////////////////////////////////////////////////


// Provides and stores standard ports by day, and secondary ports by year.
//
// Files, below the user's own OpenCPN data folder:
//   plugins/att_pi/data/StP/<year>/<month, 0-11>/<port>   one record per day
//   plugins/att_pi/data/ScP/<year>/<port>                 one record
// Each starts with a time stamp, which is not used: it depends on the time zone.
class ATTPortFactory
{
    
     
WX_DECLARE_HASH_MAP( long,
                     ATTSecondaryPort,
                     wxIntegerHash,
                     wxIntegerEqual,
                     ScPsList );
WX_DECLARE_HASH_MAP( long, 
                     ATTStandardPort,
                     wxIntegerHash,
                     wxIntegerEqual,
                     StPsList );   
    
    
WX_DECLARE_STRING_HASH_MAP( 
                     ScPsList,
                     ScPs );
WX_DECLARE_STRING_HASH_MAP( 
                     StPsList,
                     StPs );

    static long dayKey( const wxDateTime & );  // 20270131
    static long yearKey( const wxDateTime & ); // 20270101

    static wxString toFileName( const wxString & );
    static wxString fromFileName( const wxString & );

    bool writeRecord( const wxString& dir, const wxString& name, const wxDateTime & first,
                      wxFileOffset pos, const char* record, size_t size ) const;

    void copyOldData( const wxString& old_path ) const;
    wxArrayString listFiles( const wxString& dir ) const;

    void Load();
    void loadStandardPort( const wxString& );
    void loadSecondaryPort( const wxString& );

public:

    wxString path_to;
    wxString s;
    
    static const wxString pathStandardPort;
    static const wxString pathSecondaryPort;
    
    ScPs ScPorts;
    StPs StPorts;
    
    ATTPortFactory( );
    ~ATTPortFactory();
    
    bool hasStandardPort( const wxString&, const  wxDateTime & ) ;
    bool hasSecondaryPort(const  wxString&, const  wxDateTime & ) ;
     
    ATTStandardPort & getStandardPort( const wxString&, const  wxDateTime & );
    ATTSecondaryPort & getSecondaryPort(const  wxString&, const  wxDateTime & );
    
    // false if the file could not be written; the port is then only kept until OpenCPN closes
    bool saveStandardPort(const  wxDateTime &,const  ATTStandardPort& );   
    bool saveSecondaryPort( const wxDateTime &,const  ATTSecondaryPort& );
    
    wxArrayString
    getStandardPorts(const  wxDateTime &) const;
    wxArrayString
    getSecondaryPorts(const  wxDateTime &) const;
    

    
    
    
    
};



#endif //__ATTSERVICES_H__

