/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */


/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefGUI_CScaleBox.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CScaleBox::CScaleBox( void )
    : CPanel( "ScaleBox" )
    , m_scaleX( 1.0f )
    , m_scaleY( 1.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CScaleBox::CScaleBox( const CString& widgetTypeName )
    : CPanel( widgetTypeName )
    , m_scaleX( 1.0f )
    , m_scaleY( 1.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CScaleBox::~CScaleBox()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWidget*
CScaleBox::Create( void )
{GUCEF_TRACE;

    return GUCEF_NEW CScaleBox();
}

/*-------------------------------------------------------------------------*/

void
CScaleBox::ResetContentScale( void )
{GUCEF_TRACE;

    m_scaleX = 1.0f;
    m_scaleY = 1.0f;
}

/*-------------------------------------------------------------------------*/

void
CScaleBox::UpdateContentScale( Int32 designWidth, Int32 designHeight )
{GUCEF_TRACE;

    const CRect& rect = GetRect();
    ComputeScale( GetPropertyRef( EWidgetProperty_Stretch ), GetPropertyRef( EWidgetProperty_StretchDirection ), GetFloatProperty( EWidgetProperty_StretchScale ),
                  rect.width, rect.height, designWidth, designHeight, m_scaleX, m_scaleY );
}

/*-------------------------------------------------------------------------*/

void
CScaleBox::ComputeScale( const CString& stretch, const CString& direction, Float32 userScale, Int32 boxWidth, Int32 boxHeight, Int32 designWidth, Int32 designHeight, Float32& scaleX, Float32& scaleY )
{GUCEF_TRACE;

    scaleX = 1.0f;
    scaleY = 1.0f;
    if ( stretch == "None" || stretch.IsNULLOrEmpty() )
        return;

    if ( stretch == "UserSpecified" )
    {
        if ( userScale > 0.0f )
        {
            scaleX = userScale;
            scaleY = userScale;
        }
    }
    else
    {
        if ( designWidth <= 0 || designHeight <= 0 || boxWidth <= 0 || boxHeight <= 0 )
            return;
        const Float32 fitX = (Float32) boxWidth / (Float32) designWidth;
        const Float32 fitY = (Float32) boxHeight / (Float32) designHeight;
        if ( stretch == "Fill" )
        {
            scaleX = fitX;
            scaleY = fitY;
        }
        else
        if ( stretch == "ScaleToFit" )
        {
            scaleX = scaleY = fitX < fitY ? fitX : fitY;
        }
        else
        if ( stretch == "ScaleToFitX" )
        {
            scaleX = scaleY = fitX;
        }
        else
        if ( stretch == "ScaleToFitY" )
        {
            scaleX = scaleY = fitY;
        }
        else
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "ScaleBox: The Stretch \"" << stretch << "\" is not known, the content is not scaled" );
            return;
        }
    }

    if ( direction == "DownOnly" )
    {
        if ( scaleX > 1.0f ) scaleX = 1.0f;
        if ( scaleY > 1.0f ) scaleY = 1.0f;
    }
    else
    if ( direction == "UpOnly" )
    {
        if ( scaleX < 1.0f ) scaleX = 1.0f;
        if ( scaleY < 1.0f ) scaleY = 1.0f;
    }
}

/*-------------------------------------------------------------------------*/

bool
CScaleBox::GetNaturalSize( Int32& width, Int32& height ) const
{GUCEF_TRACE;

    return GetExtentNaturalSize( width, height );
}

/*-------------------------------------------------------------------------*/

bool
CScaleBox::GetContentScale( Float32& scaleX, Float32& scaleY ) const
{GUCEF_TRACE;

    scaleX = m_scaleX;
    scaleY = m_scaleY;
    return true;
}

/*-------------------------------------------------------------------------*/

const CString&
CScaleBox::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::GUI::CScaleBox";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
