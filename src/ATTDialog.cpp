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

#include "ATTDialog.h"
#include "window_header.h"
#include "ATTCalculation.h"
#include "ATTServices.h"
#include "ATTTime.h"
#include "ATTPortFactory.h"
#include "ATTTimeValidator.h"
///////////////////////////////////////////////////////////////////////////
#include <cmath>
#include <limits>
#include <wx/dateevt.h>
#include <wx/valnum.h>


ATTDialog::ATTDialog( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxDialog( parent, id, title, pos, size, style )
{
    m_StPStored = false;
    att_calculation = new ATTCalculation();
    att_factory = new ATTPortFactory();
    my_validator = new ATTTimeValidator();;
    my_dvalidator = new wxFloatingPointValidator< double >() ;
    CreateLayout();     

}

void ATTDialog::CreateLayout( )
{
    // The page scrolls, the buttons and messages stay below it
    wxWindow* bottom = this;
#ifdef OWN_TITLE_ROW
    m_scrolled = new android_dialog::ScrolledPage( this );
    m_page = m_scrolled->Contents();
#else
    m_scrolled = new wxScrolledWindow( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxHSCROLL | wxVSCROLL | wxTAB_TRAVERSAL );
    m_scrolled->SetScrollRate( m_scrolled->GetCharWidth(), m_scrolled->GetCharHeight() );
    m_page = m_scrolled;
#endif
    main_sizer = new wxBoxSizer( wxVERTICAL );

    wxStaticBoxSizer* sbSizer0;
    sbSizer0 = new wxStaticBoxSizer( new wxStaticBox( m_page, wxID_ANY, _("General info") ), wxHORIZONTAL );
    main_sizer->Add(sbSizer0);
    
    wxStaticText* m_DateLabel = new wxStaticText( m_page, wxID_ANY, _("Date"), wxDefaultPosition, wxDefaultSize, 0 );
    sbSizer0->Add(m_DateLabel,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );
    
    m_Date = new TouchDate( m_page );
    sbSizer0->Add(m_Date,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 ); 
    m_Date->Connect(  wxEVT_DATE_CHANGED , wxCommandEventHandler( ATTDialog::OnSetDate ), NULL, this);
     

  
    
    wxStaticBoxSizer* sbSizer1;
    sbSizer1 = new wxStaticBoxSizer( new wxStaticBox( m_page, wxID_ANY, _("Tide") ), wxHORIZONTAL );
    main_sizer->Add(sbSizer1);
    
    wxStaticBoxSizer* sbStPSizer;
    sbStPSizer = new wxStaticBoxSizer( new wxStaticBox( m_page, wxID_ANY, _("Standard Port") ), wxVERTICAL );
    sbSizer1->Add(sbStPSizer,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        5 );
    
    wxFlexGridSizer * _stp_name_sizer = new  wxFlexGridSizer 	( 	2   );
    sbStPSizer->Add( _stp_name_sizer);
    
    
        
    wxStaticText* m_StPNameLabel = new wxStaticText( m_page, wxID_ANY, _("Name"), wxDefaultPosition, wxDefaultSize, 0 );
    _stp_name_sizer->Add(m_StPNameLabel,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );
    
#ifdef OWN_TITLE_ROW
    m_StPName = new PortControl( m_page );
#else
    m_StPName = new PortControl( m_page, wxID_ANY );
#endif
    _stp_name_sizer->Add(m_StPName,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );
    m_StPName->Connect(  wxEVT_TEXT , wxCommandEventHandler( ATTDialog::OnStPEnter ), NULL, this);
       
    
    
    
    wxFlexGridSizer * _stp_tide_sizer = new  wxFlexGridSizer 	( 	3   );
    sbStPSizer->Add( _stp_tide_sizer);
    
          
    wxStaticText* m_StPLW1Label = new wxStaticText( m_page, wxID_ANY, _("LW1"), wxDefaultPosition, wxDefaultSize, 0 );
    _stp_tide_sizer->Add(m_StPLW1Label,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );
    
    m_StPLW1T= new wxTextCtrl (m_page, wxID_ANY,wxEmptyString,wxDefaultPosition,wxDefaultSize,0, *my_validator );
    _stp_tide_sizer->Add(m_StPLW1T,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 ); 
   
    m_StPLW1H= new wxTextCtrl (m_page, wxID_ANY ,wxEmptyString,wxDefaultPosition,wxDefaultSize,0, *my_dvalidator );
    _stp_tide_sizer->Add(m_StPLW1H,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );   
    
    wxStaticText* m_StPHW1Label = new wxStaticText( m_page, wxID_ANY, _("HW1"), wxDefaultPosition, wxDefaultSize, 0 );
    _stp_tide_sizer->Add(m_StPHW1Label,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );
    
    m_StPHW1T= new wxTextCtrl (m_page, wxID_ANY,wxEmptyString,wxDefaultPosition,wxDefaultSize,0, *my_validator  );
    _stp_tide_sizer->Add(m_StPHW1T,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );  
    
    m_StPHW1H= new wxTextCtrl (m_page, wxID_ANY ,wxEmptyString,wxDefaultPosition,wxDefaultSize,0, *my_dvalidator );
    _stp_tide_sizer->Add(m_StPHW1H,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );  
    
    wxStaticText* m_StPLW2Label = new wxStaticText( m_page, wxID_ANY, _("LW2"), wxDefaultPosition, wxDefaultSize, 0 );
    _stp_tide_sizer->Add(m_StPLW2Label,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );
    
    m_StPLW2T= new wxTextCtrl (m_page, wxID_ANY ,wxEmptyString,wxDefaultPosition,wxDefaultSize,0, *my_validator );
    _stp_tide_sizer->Add(m_StPLW2T,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );  
    
    m_StPLW2H= new wxTextCtrl (m_page, wxID_ANY ,wxEmptyString,wxDefaultPosition,wxDefaultSize,0, *my_dvalidator );
    _stp_tide_sizer->Add(m_StPLW2H,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );  
    
    
    wxStaticText* m_StPHW2Label = new wxStaticText( m_page, wxID_ANY, _("HW2"), wxDefaultPosition, wxDefaultSize, 0 );
    _stp_tide_sizer->Add(m_StPHW2Label,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );
    
    m_StPHW2T= new wxTextCtrl (m_page, wxID_ANY ,wxEmptyString,wxDefaultPosition,wxDefaultSize,0, *my_validator );
    _stp_tide_sizer->Add(m_StPHW2T,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );  
    
    m_StPHW2H= new wxTextCtrl (m_page, wxID_ANY ,wxEmptyString,wxDefaultPosition,wxDefaultSize,0, *my_dvalidator );
    _stp_tide_sizer->Add(m_StPHW2H,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );  
    
    
    
    
    
    
    
    wxStaticBoxSizer* sbScPSizer;
    sbScPSizer = new wxStaticBoxSizer( new wxStaticBox( m_page, wxID_ANY, _("Secondary Port") ), wxVERTICAL );
    sbSizer1->Add(sbScPSizer,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        5 );   
    
    wxFlexGridSizer * _scp_name_sizer = new  wxFlexGridSizer 	( 	2   );
    sbScPSizer->Add( _scp_name_sizer);
    
    
    wxStaticText* m_ScPNameLabel = new wxStaticText( m_page, wxID_ANY, _("Name"), wxDefaultPosition, wxDefaultSize, 0 );
    _scp_name_sizer->Add(m_ScPNameLabel,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );
    
#ifdef OWN_TITLE_ROW
    m_ScPName = new PortControl( m_page );
#else
    m_ScPName = new PortControl( m_page, wxID_ANY );
#endif
    _scp_name_sizer->Add(m_ScPName,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );
    m_ScPName->Connect(  wxEVT_TEXT , wxCommandEventHandler( ATTDialog::OnScPEnter ), NULL, this);
       
     
    wxFlexGridSizer * _scp_tide_sizer = new  wxFlexGridSizer 	( 	3   );
    sbScPSizer->Add( _scp_tide_sizer);
    
    
        
          
    wxStaticText* m_ScPLW1Label = new wxStaticText( m_page, wxID_ANY, _("LW1"), wxDefaultPosition, wxDefaultSize);
    _scp_tide_sizer->Add(m_ScPLW1Label,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3
        );   
    
    m_ScPLW1T= new wxTextCtrl (m_page, wxID_ANY, _(""), wxDefaultPosition, wxDefaultSize,  wxTE_READONLY  );
    _scp_tide_sizer->Add(m_ScPLW1T,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3
        );   
    
    m_ScPLW1H= new wxTextCtrl (m_page, wxID_ANY, _(""), wxDefaultPosition, wxDefaultSize,  wxTE_READONLY   );
    _scp_tide_sizer->Add(m_ScPLW1H,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3
        );   
    
    
    wxStaticText* m_ScPHW1Label = new wxStaticText( m_page, wxID_ANY, _("HW1"), wxDefaultPosition, wxDefaultSize, 0 );
    _scp_tide_sizer->Add(m_ScPHW1Label,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3
        );   
    
    m_ScPHW1T= new wxTextCtrl (m_page, wxID_ANY, _(""), wxDefaultPosition, wxDefaultSize,  wxTE_READONLY    );
    _scp_tide_sizer->Add(m_ScPHW1T,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3
        );   
    
    m_ScPHW1H= new wxTextCtrl (m_page, wxID_ANY, _(""), wxDefaultPosition, wxDefaultSize,  wxTE_READONLY    );
    _scp_tide_sizer->Add(m_ScPHW1H,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3
        );    
    
        wxStaticText* m_ScPLW2Label = new wxStaticText( m_page, wxID_ANY, _("LW2"), wxDefaultPosition, wxDefaultSize, 0 );
    _scp_tide_sizer->Add(m_ScPLW2Label,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3
        );   
    
    m_ScPLW2T= new wxTextCtrl (m_page, wxID_ANY, _(""), wxDefaultPosition, wxDefaultSize,  wxTE_READONLY    );
    _scp_tide_sizer->Add(m_ScPLW2T,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3
        );    
    
    m_ScPLW2H= new wxTextCtrl (m_page, wxID_ANY, _(""), wxDefaultPosition, wxDefaultSize,  wxTE_READONLY    );
    _scp_tide_sizer->Add(m_ScPLW2H,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3
        );    
    
    
        wxStaticText* m_ScPHW2Label = new wxStaticText( m_page, wxID_ANY, _("HW2"), wxDefaultPosition, wxDefaultSize, 0 );
    _scp_tide_sizer->Add(m_ScPHW2Label,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3
        );   
    
    m_ScPHW2T= new wxTextCtrl (m_page, wxID_ANY, _(""), wxDefaultPosition, wxDefaultSize,  wxTE_READONLY    );
    _scp_tide_sizer->Add(m_ScPHW2T,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3
        );   
    
    m_ScPHW2H= new wxTextCtrl (m_page, wxID_ANY, _(""), wxDefaultPosition, wxDefaultSize,  wxTE_READONLY    );
    _scp_tide_sizer->Add(m_ScPHW2H,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3
        );   
    
    
    
    
    
    
    wxStaticBoxSizer* sbSizer2;
    sbSizer2 = new wxStaticBoxSizer( new wxStaticBox( m_page, wxID_ANY, _("Calculation") ), wxVERTICAL );

    
    wxFlexGridSizer * _scp_tide_calc_sizer = new  wxFlexGridSizer 	( 	8   );
    sbSizer2->Add( _scp_tide_calc_sizer);
    
    wxStaticText* m_ScPCalcHolderLabel = new wxStaticText( m_page, wxID_ANY, _("Port"), wxDefaultPosition, wxDefaultSize, 0 );
    _scp_tide_calc_sizer->Add(m_ScPCalcHolderLabel,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );
    
     wxStaticText* m_ScPCalcHWLabel = new wxStaticText( m_page, wxID_ANY, _("HW"), wxDefaultPosition, wxDefaultSize, 0 );
    _scp_tide_calc_sizer->Add(m_ScPCalcHWLabel,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );
     
    wxStaticText* m_ScPCalcLWLabel = new wxStaticText( m_page, wxID_ANY, _("LW"), wxDefaultPosition, wxDefaultSize, 0 );
    _scp_tide_calc_sizer->Add(m_ScPCalcLWLabel,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );   
    
      wxStaticText* m_ScPCalcMHWSLabel = new wxStaticText( m_page, wxID_ANY, _("MHWS"), wxDefaultPosition, wxDefaultSize, 0 );
    _scp_tide_calc_sizer->Add(m_ScPCalcMHWSLabel,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );
  
      wxStaticText* m_ScPCalcMHWNLabel = new wxStaticText( m_page, wxID_ANY, _("MHWN"), wxDefaultPosition, wxDefaultSize, 0 );
    _scp_tide_calc_sizer->Add(m_ScPCalcMHWNLabel,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );

      wxStaticText* m_ScPCalcMLWSLabel = new wxStaticText( m_page, wxID_ANY, _("MLWS"), wxDefaultPosition, wxDefaultSize, 0 );
    _scp_tide_calc_sizer->Add(m_ScPCalcMLWSLabel,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );
  
      wxStaticText* m_ScPCalcMLWNLabel = new wxStaticText( m_page, wxID_ANY, _("MLWN"), wxDefaultPosition, wxDefaultSize, 0 );
    _scp_tide_calc_sizer->Add(m_ScPCalcMLWNLabel,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );
    
       wxStaticText* m_ScPCalcSCLabel = new wxStaticText( m_page, wxID_ANY, _("SC"), wxDefaultPosition, wxDefaultSize, 0 );
    _scp_tide_calc_sizer->Add(m_ScPCalcSCLabel,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );   
    
    
     m_StPName2Label = new wxStaticText( m_page, wxID_ANY, _(""), wxDefaultPosition, wxDefaultSize, 0 );
    _scp_tide_calc_sizer->Add(m_StPName2Label,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );
   
    // --- times for HW
    wxFlexGridSizer * _scp_hw_calc_sizer = new  wxFlexGridSizer 	( 	2   );
    _scp_tide_calc_sizer->Add( _scp_hw_calc_sizer);
    
    m_ScPHWT1= new wxTextCtrl (m_page, wxID_ANY,wxEmptyString,wxDefaultPosition,wxDefaultSize,0, *my_validator );
    _scp_hw_calc_sizer->Add(m_ScPHWT1,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );  
    *m_ScPHWT1 << "0000";
    
    m_ScPHWT2= new wxTextCtrl (m_page, wxID_ANY ,wxEmptyString,wxDefaultPosition,wxDefaultSize,0, *my_validator);
    _scp_hw_calc_sizer->Add(m_ScPHWT2,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );   
    *m_ScPHWT2 << "0600";
        
    wxStaticText* m_ScPHWT1and1 = new wxStaticText( m_page, wxID_ANY, _("and"), wxDefaultPosition, wxDefaultSize, 0 );
    _scp_hw_calc_sizer->Add(m_ScPHWT1and1,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );
     wxStaticText* m_ScPHWT1and2 = new wxStaticText( m_page, wxID_ANY, _("and"), wxDefaultPosition, wxDefaultSize, 0 );
    _scp_hw_calc_sizer->Add(m_ScPHWT1and2,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );
    
      
    m_ScPHWT3= new wxTextCtrl (m_page, wxID_ANY,wxEmptyString,wxDefaultPosition,wxDefaultSize,0, *my_validator );
    _scp_hw_calc_sizer->Add(m_ScPHWT3,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );  
     *m_ScPHWT3 << "1200";
    
    m_ScPHWT4= new wxTextCtrl (m_page, wxID_ANY,wxEmptyString,wxDefaultPosition,wxDefaultSize,0, *my_validator );
    _scp_hw_calc_sizer->Add(m_ScPHWT4,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );    
    *m_ScPHWT4 << "1800";

      // --- times for LW
    wxFlexGridSizer * _scp_lw_calc_sizer = new  wxFlexGridSizer 	( 	2   );
    _scp_tide_calc_sizer->Add( _scp_lw_calc_sizer);
    
    m_ScPLWT1= new wxTextCtrl (m_page, wxID_ANY,wxEmptyString,wxDefaultPosition,wxDefaultSize,0, *my_validator );
    _scp_lw_calc_sizer->Add(m_ScPLWT1,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );   
    *m_ScPLWT1 << "0100";
    
    m_ScPLWT2= new wxTextCtrl (m_page, wxID_ANY,wxEmptyString,wxDefaultPosition,wxDefaultSize,0, *my_validator );
    _scp_lw_calc_sizer->Add(m_ScPLWT2,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );   
    *m_ScPLWT2 << "0800";
        
    wxStaticText* m_ScPLWT1and1 = new wxStaticText( m_page, wxID_ANY, _("and"), wxDefaultPosition, wxDefaultSize, 0 );
    _scp_lw_calc_sizer->Add(m_ScPLWT1and1,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );
     wxStaticText* m_ScPLWT1and2 = new wxStaticText( m_page, wxID_ANY, _("and"), wxDefaultPosition, wxDefaultSize, 0 );
    _scp_lw_calc_sizer->Add(m_ScPLWT1and2,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );
    
      
    m_ScPLWT3= new wxTextCtrl (m_page, wxID_ANY,wxEmptyString,wxDefaultPosition,wxDefaultSize,0, *my_validator );
    _scp_lw_calc_sizer->Add(m_ScPLWT3,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );  
    *m_ScPLWT3 << "1400";
    
    m_ScPLWT4= new wxTextCtrl (m_page, wxID_ANY,wxEmptyString,wxDefaultPosition,wxDefaultSize,0, *my_validator );
    _scp_lw_calc_sizer->Add(m_ScPLWT4,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 ); 
    *m_ScPLWT4 << "2000";   
    
    // mean leavel on st p
    
    m_StPMHWS= new wxTextCtrl (m_page, wxID_ANY ,wxEmptyString,wxDefaultPosition,wxDefaultSize,0, *my_dvalidator );
    _scp_tide_calc_sizer->Add(m_StPMHWS,
        0,            // make vertically stretchable
            // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );  
    *m_StPMHWS << 0;   
    
    m_StPMHWN= new wxTextCtrl (m_page, wxID_ANY ,wxEmptyString,wxDefaultPosition,wxDefaultSize,0, *my_dvalidator );
    _scp_tide_calc_sizer->Add(m_StPMHWN,
        0,            // make vertically stretchable
            // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );  
    *m_StPMHWN << 0;   
      
    m_StPMLWS= new wxTextCtrl (m_page, wxID_ANY ,wxEmptyString,wxDefaultPosition,wxDefaultSize,0, *my_dvalidator );
    _scp_tide_calc_sizer->Add(m_StPMLWS,
        0,            // make vertically stretchable
            // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );  
    *m_StPMLWS << 0;   
    
    m_StPMLWN= new wxTextCtrl (m_page, wxID_ANY ,wxEmptyString,wxDefaultPosition,wxDefaultSize,0, *my_dvalidator );
    _scp_tide_calc_sizer->Add(m_StPMLWN,
        0,            // make vertically stretchable
            // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );  
     *m_StPMLWN << 0;   
        
    m_StPSC= new wxTextCtrl (m_page, wxID_ANY  ,wxEmptyString,wxDefaultPosition,wxDefaultSize,0, *my_dvalidator);
    _scp_tide_calc_sizer->Add(m_StPSC,
        0,            // make vertically stretchable
            // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );   
    *m_StPSC << 0;
    
    // differences for secondary port 
    
    m_ScPName2Label = new wxStaticText( m_page, wxID_ANY, _(""), wxDefaultPosition, wxDefaultSize, 0 );
    _scp_tide_calc_sizer->Add(m_ScPName2Label,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );
  
          // --- differences for HW
    wxFlexGridSizer * _scp_diff_hw_calc_sizer = new  wxFlexGridSizer 	( 	2   );
    _scp_tide_calc_sizer->Add( _scp_diff_hw_calc_sizer);
    
    m_ScPDHWT1= new wxTextCtrl (m_page, wxID_ANY ,wxEmptyString,wxDefaultPosition,wxDefaultSize,0, *my_validator);
    _scp_diff_hw_calc_sizer->Add(m_ScPDHWT1,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );  
     *m_ScPDHWT1 << "0000";
    
    m_ScPDHWT2= new wxTextCtrl (m_page, wxID_ANY ,wxEmptyString,wxDefaultPosition,wxDefaultSize,0, *my_validator);
    _scp_diff_hw_calc_sizer->Add(m_ScPDHWT2,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );   
    *m_ScPDHWT2 << "0000";
    
      // --- differences for LW
    wxFlexGridSizer * _scp_diff_lw_calc_sizer = new  wxFlexGridSizer 	( 	2   );
    _scp_tide_calc_sizer->Add( _scp_diff_lw_calc_sizer);
    
    m_ScPDLWT1= new wxTextCtrl (m_page, wxID_ANY ,wxEmptyString,wxDefaultPosition,wxDefaultSize,0, *my_validator);
    _scp_diff_lw_calc_sizer->Add(m_ScPDLWT1,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );  
    *m_ScPDLWT1 << "0000";
    
    m_ScPDLWT2= new wxTextCtrl (m_page, wxID_ANY ,wxEmptyString,wxDefaultPosition,wxDefaultSize,0, *my_validator);
    _scp_diff_lw_calc_sizer->Add(m_ScPDLWT2,
        1,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );  
    *m_ScPDLWT2 << "0000"; 
        
    
    
    
        
    m_ScPMHWS= new wxTextCtrl (m_page, wxID_ANY  ,wxEmptyString,wxDefaultPosition,wxDefaultSize,0, *my_dvalidator);
    _scp_tide_calc_sizer->Add(m_ScPMHWS,
        0,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );  
    *m_ScPMHWS << 0; 
    
    m_ScPMHWN= new wxTextCtrl (m_page, wxID_ANY  ,wxEmptyString,wxDefaultPosition,wxDefaultSize,0, *my_dvalidator);
    _scp_tide_calc_sizer->Add(m_ScPMHWN,
        0,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );  
    *m_ScPMHWN << 0; 
      
    m_ScPMLWS= new wxTextCtrl (m_page, wxID_ANY ,wxEmptyString,wxDefaultPosition,wxDefaultSize,0, *my_dvalidator );
    _scp_tide_calc_sizer->Add(m_ScPMLWS,
        0,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );    
    *m_ScPMLWS << 0; 
    
    m_ScPMLWN= new wxTextCtrl (m_page, wxID_ANY ,wxEmptyString,wxDefaultPosition,wxDefaultSize,0, *my_dvalidator );
    _scp_tide_calc_sizer->Add(m_ScPMLWN,
        0,            // make vertically stretchable
        wxEXPAND |    // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );    
    *m_ScPMLWN << 0; 
    
    m_ScPSC= new wxTextCtrl (m_page, wxID_ANY ,wxEmptyString,wxDefaultPosition,wxDefaultSize,0, *my_dvalidator );
    _scp_tide_calc_sizer->Add(m_ScPSC,
        0,            // make vertically stretchable
            // make horizontally stretchable
        wxALL,        //   and make border all around
        3 );  
    *m_ScPSC << 0;
    
    main_sizer->Add(sbSizer2);
    
     
    wxFlexGridSizer* sbButtonSizer = new wxFlexGridSizer(  3 );
    
    
    m_bSave = new wxButton( bottom, wxID_ANY, _("Save")); 
     sbButtonSizer->Add(m_bSave,
        0,            // make vertically stretchable
            // make horizontally stretchable
        wxALL,        //   and make border all around
        3);
    m_bCalculate = new wxButton( bottom, wxID_ANY, _("CALCULATE!")); 
     sbButtonSizer->Add(m_bCalculate,
        0,            // make vertically stretchable
            // make horizontally stretchable
        wxALL,        //   and make border all around
        3);
    m_bClose = new wxButton( bottom, wxID_ANY, _("Close")); 
     sbButtonSizer->Add(m_bClose,
        0,            // make vertically stretchable
            // make horizontally stretchable
        wxALL,        //   and make border all around
        3);
    m_bSave->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( ATTDialog::OnSave ) , NULL, this);
    m_bClose->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( ATTDialog::OnClose ) , NULL, this);
    m_bCalculate->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( ATTDialog::OnCalculate ), NULL, this );
        
     
     
    m_Status = new wxStaticText( bottom, wxID_ANY, wxEmptyString );

    UpdatePortLists();
    Bind( wxEVT_TEXT, &ATTDialog::OnInputChanged, this );
    
    
    

    m_page->SetSizer( main_sizer );
    // As wide as a time difference or a height needs: text fields are twice as
    // wide without this
#ifdef OWN_TITLE_ROW
    const wxSize field( android_dialog::TextSize( "-0000" ).x + android_dialog::LineHeight(), -1 );
#else
    const wxSize field( GetTextExtent( "-0000" ).x + GetCharHeight(), -1 );
#endif
    for ( wxWindow* child : m_page->GetChildren() )
        if ( wxDynamicCast( child, wxTextCtrl ) ) child->SetMinSize( field );
    wxBoxSizer* outer = new wxBoxSizer( wxVERTICAL );
    outer->Add( m_scrolled, 1, wxEXPAND );
    outer->Add( m_Status, 0, wxEXPAND | wxALL, 5 );
    m_Status->Hide();
#ifdef OWN_TITLE_ROW
    outer->Add( RowWithCorner( this, sbButtonSizer, 0, false ), 0, wxEXPAND );
    SetSizerWithHeader( this, outer, 2 * m_page->GetCharHeight() );
    FitWithHeader( this, m_scrolled );
#else
    outer->Add( sbButtonSizer );
    SetSizer( outer );
    // As large as everything needs, with a line for messages, if the screen has the room, and it can be made
    // much smaller: then the page scrolls
    const wxSize all = main_sizer->GetMinSize();
    const wxSize buttons = sbButtonSizer->GetMinSize();
    wxSize size = ClientToWindowSize( wxSize( wxMax( all.x, buttons.x ), all.y + m_Status->GetBestSize().y + 10 + buttons.y ) );
    const wxSize screen = wxGetClientDisplayRect().GetSize();
    if ( size.y > screen.y ) size.x += wxSystemSettings::GetMetric( wxSYS_VSCROLL_X, this );
    if ( size.x > screen.x ) size.y += wxSystemSettings::GetMetric( wxSYS_HSCROLL_Y, this );
    size.DecTo( screen );
    SetMinSize( ClientToWindowSize( wxSize( buttons.x, buttons.y + 6 * GetCharHeight() ) ) );
    SetSize( size );
    Layout();
    Centre( wxBOTH );
#endif
}

// After a label got a longer text
void ATTDialog::FitContents()
{
#ifdef OWN_TITLE_ROW
    m_scrolled->FitContents();
#else
    // Wider for a longer label, if all of the width was shown until now
    const int more = main_sizer->GetMinSize().x - m_scrolled->GetClientSize().x;
    if ( more > 0 && !m_scrolled->HasScrollbar( wxHORIZONTAL ) )
        SetSize( wxMin( GetSize().x + more, wxGetClientDisplayRect().width ), GetSize().y );
    m_scrolled->FitInside();
#endif
}



#ifdef OWN_TITLE_ROW
// The screen can have been turned, or the colours changed, since it was closed
bool ATTDialog::Show( bool show )
{
    if ( show )
    {
        UpdateHeader( this );
        android_dialog::PlaceOnScreen( this, GetRect() );
    }
    return wxDialog::Show( show );
}
#endif

ATTDialog::~ATTDialog()
{
    delete att_calculation;
    delete att_factory;
    delete my_validator;
    delete my_dvalidator;
}


// Text for a height, empty if there is none
static wxString HeightText( double height )
{
    wxString text;
    if ( !std::isnan( height ) )
        text << std::floor( height * 100. + 0.5 ) / 100.;
    return text;
}


void ATTDialog::ShowStatus( const wxString& text )
{
    m_Status->SetLabel( text );
    // Takes room from the page only while there is a message
    if ( !text.empty() ) m_Status->Wrap( GetClientSize().x - 10 );
    if ( text.empty() && !m_Status->IsShown() ) return;
    m_Status->Show( !text.empty() );
    Layout();
    FitContents();
}

void ATTDialog::ClearResults()
{
    wxTextCtrl * const results[] = { m_ScPLW1T, m_ScPLW1H, m_ScPHW1T, m_ScPHW1H,
                                     m_ScPLW2T, m_ScPLW2H, m_ScPHW2T, m_ScPHW2H };
    for ( wxTextCtrl * ctrl : results )
        ctrl->ChangeValue( wxEmptyString );
}

void ATTDialog::OnInputChanged( wxCommandEvent& event )
{
    wxTextCtrl * const tides[] = { m_StPLW1T, m_StPLW1H, m_StPHW1T, m_StPHW1H,
                                   m_StPLW2T, m_StPLW2H, m_StPHW2T, m_StPHW2H };
    for ( wxTextCtrl * ctrl : tides )
    {
        if ( event.GetEventObject() == ctrl )
            m_StPStored = false;
    }
    // The results no longer belong to what is entered
    ClearResults();
    ShowStatus( wxEmptyString );
    event.Skip();
}


void ATTDialog::UpdatePortLists()
{
    const wxString stp = m_StPName->GetValue();
    const wxString scp = m_ScPName->GetValue();

    m_StPName->Clear();
    m_StPName->Append(att_factory->getStandardPorts ( m_Date->GetValue()) );
    m_StPName->ChangeValue( stp );
    m_StPName2Label->SetLabel( stp );

    m_ScPName->Clear();
    m_ScPName->Append(att_factory->getSecondaryPorts ( m_Date->GetValue()) );
    m_ScPName->ChangeValue( scp );
    m_ScPName2Label->SetLabel( scp );
}


void ATTDialog::OnSetDate( wxCommandEvent& event )
{
    UpdatePortLists();

    // Tides saved for the date before must not stay for this one. Tides that were
    // typed and not saved do stay.
    const wxString portname = m_StPName->GetValue();
    if ( att_factory->hasStandardPort( portname, m_Date->GetValue() ) )
        LoadStandardPort( portname );
    else if ( m_StPStored )
    {
        wxTextCtrl * const tides[] = { m_StPLW1T, m_StPLW1H, m_StPHW1T, m_StPHW1H,
                                       m_StPLW2T, m_StPLW2H, m_StPHW2T, m_StPHW2H };
        for ( wxTextCtrl * ctrl : tides )
            ctrl->ChangeValue( wxEmptyString );
        m_StPStored = false;
    }
    if ( att_factory->hasSecondaryPort( m_ScPName->GetValue(), m_Date->GetValue() ) )
        LoadSecondaryPort( m_ScPName->GetValue() );

    ClearResults();
    ShowStatus( wxEmptyString );
    event.Skip();
}


bool ATTDialog::ReadTime( wxTextCtrl* ctrl, const wxString& name, bool is_difference, double& time )
{
    const wxString text = ctrl->GetValue();
    ATTTime atttime( text );
    time = atttime.normalized_atttime();
    if ( atttime.isValid() && ( is_difference || !text.Contains( "-" ) ) )
        return true;

    if ( is_difference )
        ShowStatus( wxString::Format( _("%s: enter a time difference as four digits, such as -0015 or 0020."), name ) );
    else
        ShowStatus( wxString::Format( _("%s: enter a time as four digits, such as 0534."), name ) );
    ctrl->SetFocus();
    return false;
}

bool ATTDialog::ReadHeight( wxTextCtrl* ctrl, const wxString& name, double& height )
{
    const wxString text = ctrl->GetValue();
    height = 0.;
    if ( ( text.ToDouble( &height ) || text.ToCDouble( &height ) ) && std::fabs( height ) < 100. )
        return true;

    ShowStatus( wxString::Format( _("%s: enter a height, such as 4.5."), name ) );
    ctrl->SetFocus();
    return false;
}

bool ATTDialog::ReadTide( wxTextCtrl* time_ctrl, wxTextCtrl* height_ctrl, const wxString& name, double& time, double& height )
{
    // Some days have three tides only
    if ( time_ctrl->IsEmpty() && height_ctrl->IsEmpty() )
    {
        time = height = std::numeric_limits<double>::quiet_NaN();
        return true;
    }
    const wxString field = wxString( _("Standard Port") ) + " " + name;
    return ReadTime( time_ctrl, field, false, time ) && ReadHeight( height_ctrl, field, height );
}

bool ATTDialog::ReadStandardPort( ATTStandardPort& port )
{
    port.m_StPName = m_StPName->GetValue();
    if ( !ReadTide( m_StPLW1T, m_StPLW1H, _("LW1"), port.m_StPLW1T, port.m_StPLW1H )
      || !ReadTide( m_StPHW1T, m_StPHW1H, _("HW1"), port.m_StPHW1T, port.m_StPHW1H )
      || !ReadTide( m_StPLW2T, m_StPLW2H, _("LW2"), port.m_StPLW2T, port.m_StPLW2H )
      || !ReadTide( m_StPHW2T, m_StPHW2H, _("HW2"), port.m_StPHW2T, port.m_StPHW2H ) )
        return false;

    if ( std::isnan( port.m_StPLW1T ) && std::isnan( port.m_StPHW1T )
      && std::isnan( port.m_StPLW2T ) && std::isnan( port.m_StPHW2T ) )
    {
        ShowStatus( _("Enter the tides of the standard port first.") );
        m_StPLW1T->SetFocus();
        return false;
    }
    return true;
}

bool ATTDialog::ReadSecondaryPort( ATTSecondaryPort& port )
{
    port.m_ScPName = m_ScPName->GetValue();
    const wxString hw = wxString( _("Calculation") ) + " " + _("HW");
    const wxString lw = wxString( _("Calculation") ) + " " + _("LW");
    const wxString stp = wxString( _("Standard Port") ) + " ";
    const wxString scp = wxString( _("Secondary Port") ) + " ";

    if ( !ReadTime( m_ScPHWT1, hw, false, port.m_ScPHWT1 )
      || !ReadTime( m_ScPHWT2, hw, false, port.m_ScPHWT2 )
      || !ReadTime( m_ScPHWT3, hw, false, port.m_ScPHWT3 )
      || !ReadTime( m_ScPHWT4, hw, false, port.m_ScPHWT4 )
      || !ReadTime( m_ScPLWT1, lw, false, port.m_ScPLWT1 )
      || !ReadTime( m_ScPLWT2, lw, false, port.m_ScPLWT2 )
      || !ReadTime( m_ScPLWT3, lw, false, port.m_ScPLWT3 )
      || !ReadTime( m_ScPLWT4, lw, false, port.m_ScPLWT4 )
      || !ReadHeight( m_StPMHWS, stp + _("MHWS"), port.m_StPMHWS )
      || !ReadHeight( m_StPMHWN, stp + _("MHWN"), port.m_StPMHWN )
      || !ReadHeight( m_StPMLWS, stp + _("MLWS"), port.m_StPMLWS )
      || !ReadHeight( m_StPMLWN, stp + _("MLWN"), port.m_StPMLWN )
      || !ReadHeight( m_StPSC, stp + _("SC"), port.m_StPSC )
      || !ReadTime( m_ScPDHWT1, scp + _("HW"), true, port.m_ScPDHWT1 )
      || !ReadTime( m_ScPDHWT2, scp + _("HW"), true, port.m_ScPDHWT2 )
      || !ReadTime( m_ScPDLWT1, scp + _("LW"), true, port.m_ScPDLWT1 )
      || !ReadTime( m_ScPDLWT2, scp + _("LW"), true, port.m_ScPDLWT2 )
      || !ReadHeight( m_ScPMHWS, scp + _("MHWS"), port.m_ScPMHWS )
      || !ReadHeight( m_ScPMHWN, scp + _("MHWN"), port.m_ScPMHWN )
      || !ReadHeight( m_ScPMLWS, scp + _("MLWS"), port.m_ScPMLWS )
      || !ReadHeight( m_ScPMLWN, scp + _("MLWN"), port.m_ScPMLWN )
      || !ReadHeight( m_ScPSC, scp + _("SC"), port.m_ScPSC ) )
        return false;

    // Between these times and levels the differences are interpolated
    if ( !( port.m_ScPHWT1 < port.m_ScPHWT2 && port.m_ScPHWT2 < port.m_ScPHWT3 && port.m_ScPHWT3 < port.m_ScPHWT4 ) )
    {
        ShowStatus( wxString::Format( _("%s: the four times must be in order, such as 0000 0600 and 1200 1800."), hw ) );
        m_ScPHWT1->SetFocus();
        return false;
    }
    if ( !( port.m_ScPLWT1 < port.m_ScPLWT2 && port.m_ScPLWT2 < port.m_ScPLWT3 && port.m_ScPLWT3 < port.m_ScPLWT4 ) )
    {
        ShowStatus( wxString::Format( _("%s: the four times must be in order, such as 0000 0600 and 1200 1800."), lw ) );
        m_ScPLWT1->SetFocus();
        return false;
    }
    if ( port.m_StPMHWS == port.m_StPMHWN && port.m_ScPMHWS != port.m_ScPMHWN )
    {
        ShowStatus( _("Enter the MHWS and MHWN levels of the standard port.") );
        m_StPMHWS->SetFocus();
        return false;
    }
    if ( port.m_StPMLWS == port.m_StPMLWN && port.m_ScPMLWS != port.m_ScPMLWN )
    {
        ShowStatus( _("Enter the MLWS and MLWN levels of the standard port.") );
        m_StPMLWS->SetFocus();
        return false;
    }
    return true;
}


void ATTDialog::OnCalculate( wxCommandEvent& event )
{
    event.Skip();
    ClearResults();
    ShowStatus( wxEmptyString );

    ATTStandardPort stp;
    ATTSecondaryPort scp;
    if ( !ReadStandardPort( stp ) || !ReadSecondaryPort( scp ) )
        return;

    att_calculation->setPorts( stp, scp );
    att_calculation->calculate();

    m_ScPLW1T->ChangeValue( ATTServices::convertATTTimeAsDouble2String( att_calculation->getScPLW1T()) );
    m_ScPLW1H->ChangeValue( HeightText( att_calculation->getScPLW1H()) );
    m_ScPLW2T->ChangeValue( ATTServices::convertATTTimeAsDouble2String( att_calculation->getScPLW2T()) );
    m_ScPLW2H->ChangeValue( HeightText( att_calculation->getScPLW2H()) );
    m_ScPHW1T->ChangeValue( ATTServices::convertATTTimeAsDouble2String( att_calculation->getScPHW1T()) );
    m_ScPHW1H->ChangeValue( HeightText( att_calculation->getScPHW1H()) );
    m_ScPHW2T->ChangeValue( ATTServices::convertATTTimeAsDouble2String( att_calculation->getScPHW2T()) );
    m_ScPHW2H->ChangeValue( HeightText( att_calculation->getScPHW2H()) );
}


void ATTDialog::OnSave( wxCommandEvent& event )
{
    event.Skip();
    ShowStatus( wxEmptyString );
    const bool has_stp = !m_StPName->GetValue().empty();
    const bool has_scp = !m_ScPName->GetValue().empty();
    if ( !has_stp && !has_scp )
    {
        ShowStatus( _("Enter the name of a port to save.") );
        m_StPName->SetFocus();
        return;
    }

    ATTStandardPort stp;
    ATTSecondaryPort scp;
    if ( ( has_stp && !ReadStandardPort( stp ) ) || ( has_scp && !ReadSecondaryPort( scp ) ) )
        return;

    bool written = true;
    if ( has_stp )
    {
        written = att_factory->saveStandardPort( m_Date->GetValue(), stp );
        m_StPStored = true;
    }
    if ( has_scp )
        written = att_factory->saveSecondaryPort( m_Date->GetValue(), scp ) && written;

    UpdatePortLists();
    if ( written )
        ShowStatus( _("Saved.") );
    else
        ShowStatus( wxString::Format( _("Could not write to %s"), att_factory->path_to ) );
}


void ATTDialog::OnClose( wxCommandEvent& event )
{
    Close();
    event.Skip();
}


void ATTDialog::LoadStandardPort( const wxString& portname )
{
    const ATTStandardPort & port = att_factory->getStandardPort( portname, m_Date->GetValue());

    m_StPLW1T->ChangeValue( ATTServices::convertATTTimeAsDouble2String( port.m_StPLW1T) );
    m_StPLW1H->ChangeValue( HeightText( port.m_StPLW1H) );
    m_StPHW1T->ChangeValue( ATTServices::convertATTTimeAsDouble2String( port.m_StPHW1T) );
    m_StPHW1H->ChangeValue( HeightText( port.m_StPHW1H) );
    m_StPLW2T->ChangeValue( ATTServices::convertATTTimeAsDouble2String( port.m_StPLW2T) );
    m_StPLW2H->ChangeValue( HeightText( port.m_StPLW2H) );
    m_StPHW2T->ChangeValue( ATTServices::convertATTTimeAsDouble2String( port.m_StPHW2T) );
    m_StPHW2H->ChangeValue( HeightText( port.m_StPHW2H) );
    m_StPStored = true;
}

void ATTDialog::LoadSecondaryPort( const wxString& portname )
{
    const ATTSecondaryPort & port = att_factory->getSecondaryPort( portname, m_Date->GetValue());

    m_ScPHWT1->ChangeValue( ATTServices::convertATTTimeAsDouble2String( port.m_ScPHWT1) );
    m_ScPHWT2->ChangeValue( ATTServices::convertATTTimeAsDouble2String( port.m_ScPHWT2) );
    m_ScPHWT3->ChangeValue( ATTServices::convertATTTimeAsDouble2String( port.m_ScPHWT3) );
    m_ScPHWT4->ChangeValue( ATTServices::convertATTTimeAsDouble2String( port.m_ScPHWT4) );

    m_ScPLWT1->ChangeValue( ATTServices::convertATTTimeAsDouble2String( port.m_ScPLWT1) );
    m_ScPLWT2->ChangeValue( ATTServices::convertATTTimeAsDouble2String( port.m_ScPLWT2) );
    m_ScPLWT3->ChangeValue( ATTServices::convertATTTimeAsDouble2String( port.m_ScPLWT3) );
    m_ScPLWT4->ChangeValue( ATTServices::convertATTTimeAsDouble2String( port.m_ScPLWT4) );

    m_StPMHWS->ChangeValue( HeightText( port.m_StPMHWS) );
    m_StPMHWN->ChangeValue( HeightText( port.m_StPMHWN) );
    m_StPMLWS->ChangeValue( HeightText( port.m_StPMLWS) );
    m_StPMLWN->ChangeValue( HeightText( port.m_StPMLWN) );
    m_StPSC->ChangeValue( HeightText( port.m_StPSC) );

    m_ScPDHWT1->ChangeValue( ATTServices::convertATTTimeAsDouble2String( port.m_ScPDHWT1) );
    m_ScPDHWT2->ChangeValue( ATTServices::convertATTTimeAsDouble2String( port.m_ScPDHWT2) );
    m_ScPDLWT1->ChangeValue( ATTServices::convertATTTimeAsDouble2String( port.m_ScPDLWT1) );
    m_ScPDLWT2->ChangeValue( ATTServices::convertATTTimeAsDouble2String( port.m_ScPDLWT2) );

    m_ScPMHWS->ChangeValue( HeightText( port.m_ScPMHWS) );
    m_ScPMHWN->ChangeValue( HeightText( port.m_ScPMHWN) );
    m_ScPMLWS->ChangeValue( HeightText( port.m_ScPMLWS) );
    m_ScPMLWN->ChangeValue( HeightText( port.m_ScPMLWN) );
    m_ScPSC->ChangeValue( HeightText( port.m_ScPSC) );
}


void ATTDialog::OnStPEnter( wxCommandEvent& event )
{
    const wxString portname =  m_StPName->GetValue();
    if ( att_factory->hasStandardPort(portname, m_Date->GetValue() ) )
        LoadStandardPort( portname );
    m_StPName2Label->SetLabel( portname ) ;
    FitContents();
    event.Skip();
}

void ATTDialog::OnScPEnter( wxCommandEvent& event )
{
    const wxString portname=  m_ScPName->GetValue();
    if ( att_factory->hasSecondaryPort(portname, m_Date->GetValue() ) )
        LoadSecondaryPort( portname );
    m_ScPName2Label->SetLabel( portname );
    FitContents();
    event.Skip();
}
