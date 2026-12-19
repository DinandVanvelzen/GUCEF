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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#ifndef GUCEF_MATH_CTPIECEWISELINEARCURVE_H
#include "gucefMATH_CTPiecewiseLinearCurve.h"
#define GUCEF_MATH_CTPIECEWISELINEARCURVE_H
#endif /* GUCEF_MATH_CTPIECEWISELINEARCURVE_H ? */

#include "gucefGUI_CScaledCanvas.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef MATH::CTPiecewiseLinearCurve< Float32, 32 > TDpiCurve;

/** The lines "side:factor" of a curve; the entries that are no pair of numbers are left out */
void
ReadCurve( const CString::StringVector& lines, TDpiCurve& curve )
{
    for ( UInt32 i=0; i<(UInt32)lines.size(); ++i )
    {
        // a line holds one pair; several pairs separated by ',' are read as well
        CString::StringVector entries = lines[ i ].ParseElements( ',', false );
        for ( UInt32 e=0; e<(UInt32)entries.size(); ++e )
        {
            CString::StringVector pair = entries[ e ].ParseElements( ':', false );
            if ( 2 != pair.size() || !curve.AddPoint( CORE::StringToFloat( pair[ 0 ].Trim( true ).Trim( false ), 0.0f ), CORE::StringToFloat( pair[ 1 ].Trim( true ).Trim( false ), 1.0f ) ) )
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "ScaledCanvas: The DpiCurve line \"" << entries[ e ] << "\" is not used: the curve is full or the line is no pair of numbers" );
        }
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CScaledCanvas::CScaledCanvas( void )
    : CPanel( "ScaledCanvas" )
    , m_scale( 1.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CScaledCanvas::CScaledCanvas( const CString& widgetTypeName )
    : CPanel( widgetTypeName )
    , m_scale( 1.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CScaledCanvas::~CScaledCanvas()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWidget*
CScaledCanvas::Create( void )
{GUCEF_TRACE;

    return GUCEF_NEW CScaledCanvas();
}

/*-------------------------------------------------------------------------*/

void
CScaledCanvas::UpdateScale( void )
{GUCEF_TRACE;

    const CRect& rect = GetRect();
    m_scale = ComputeScale( GetPropertyRef( EWidgetProperty_ScaleMode ), rect.width, rect.height, GetPropertyRef( EWidgetProperty_ReferenceSize ),
                            GetFloatProperty( EWidgetProperty_Match ), GetFloatProperty( EWidgetProperty_ScaleFactor ),
                            GetStringListProperty( EWidgetProperty_DpiCurve ) );
}

/*-------------------------------------------------------------------------*/

Float32
CScaledCanvas::GetScale( void ) const
{GUCEF_TRACE;

    return m_scale;
}

/*-------------------------------------------------------------------------*/

Float32
CScaledCanvas::ComputeScale( const CString& mode, Int32 width, Int32 height, const CString& referenceSize, Float32 match, Float32 scaleFactor, const CString::StringVector& curve )
{GUCEF_TRACE;

    if ( mode == "Constant" || mode.IsNULLOrEmpty() )
        return scaleFactor > 0.0f ? scaleFactor : 1.0f;

    if ( mode == "DpiCurve" )
    {
        TDpiCurve points;
        ReadCurve( curve, points );
        if ( 0 == points.GetPointCount() || width <= 0 || height <= 0 )
            return 1.0f;
        const Float32 shortest = (Float32) ( width < height ? width : height );
        const Float32 factor = points.Evaluate( shortest );
        return factor > 0.0f ? factor : 1.0f;
    }

    CString::StringVector sides = referenceSize.ParseElements( ',', false );
    if ( 2 != sides.size() || width <= 0 || height <= 0 )
        return 1.0f;
    const Float32 referenceWidth = CORE::StringToFloat( sides[ 0 ], 0.0f );
    const Float32 referenceHeight = CORE::StringToFloat( sides[ 1 ], 0.0f );
    if ( referenceWidth <= 0.0f || referenceHeight <= 0.0f )
        return 1.0f;

    const Float32 widthRatio = (Float32) width / referenceWidth;
    const Float32 heightRatio = (Float32) height / referenceHeight;
    if ( mode == "ScreenMatch" )
        return MATH::LogLerp( widthRatio, heightRatio, MATH::Clamp01( match ) );
    if ( mode == "ScreenExpand" )
        return widthRatio < heightRatio ? widthRatio : heightRatio;
    if ( mode == "ScreenShrink" )
        return widthRatio > heightRatio ? widthRatio : heightRatio;

    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "ScaledCanvas: The ScaleMode \"" << mode << "\" is not known, the factor is 1" );
    return 1.0f;
}

/*-------------------------------------------------------------------------*/

bool
CScaledCanvas::GetContentScale( Float32& scaleX, Float32& scaleY ) const
{GUCEF_TRACE;

    scaleX = m_scale;
    scaleY = m_scale;
    return true;
}

/*-------------------------------------------------------------------------*/

const CString&
CScaledCanvas::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::GUI::CScaledCanvas";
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
