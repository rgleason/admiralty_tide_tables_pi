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

#include "ATTTime.h"
#include <wx/regex.h>
#include <wx/string.h>
///////////////////////////////////////////////////////////////////////////
#include <iostream>
#include <cmath>


ATTTime::ATTTime(const wxString & __s)
    : valid(false), minutes(0)
{
    wxString text(__s);
    text.Trim().Trim(false);

    wxRegEx zero("^[+-]?0+$");
    wxRegEx atttime("^([+-])?([0-9]{2})([0-9]{2})$");
    if (zero.Matches(text))
    {
        valid = true;
    }
    else if (atttime.Matches(text))
    {
        long _hh = 0, _mm = 0;
        atttime.GetMatch(text, 2).ToLong(&_hh);
        atttime.GetMatch(text, 3).ToLong(&_mm);
        if (_hh < 24 && _mm < 60)
        {
            valid = true;
            minutes = (int)(_hh * 60 + _mm);
            if (atttime.GetMatch(text, 1) == "-")
                minutes = -minutes;
        }
    }
}


ATTTime::ATTTime(const double t)
    : valid(false), minutes(0)
{
    // not valid: no tide entered (NaN), or nonsense from a damaged file
    if (std::fabs(t) < 100.)
    {
        valid = true;
        minutes = (int)std::floor(t * 60. + 0.5);
    }
}

ATTTime::~ATTTime()
{
}

  
double
ATTTime::normalized_atttime()
{
    return minutes / 60.;
}


wxString
ATTTime::atttime()
{
    if (!valid)
        return wxEmptyString;
    const int _m = minutes < 0 ? -minutes : minutes;
    return wxString::Format("%s%02d%02d", minutes < 0 ? "-" : "", _m / 60, _m % 60);
}
