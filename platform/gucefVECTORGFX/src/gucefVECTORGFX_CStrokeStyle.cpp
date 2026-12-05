/*
 *  gucefVECTORGFX: GUCEF module providing vector graphics: shapes, paints, rasterizing and drawings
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

#include "gucefVECTORGFX_CStrokeStyle.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CStrokeStyle::CStrokeStyle( void )
    : m_width( 1.0 )          ,
      m_join( JOIN_MITER )    ,
      m_miterLimit( 4.0 )     ,
      m_cap( CAP_BUTT )       ,
      m_dashes()              ,
      m_dashOffset( 0.0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CStrokeStyle::~CStrokeStyle()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void CStrokeStyle::SetWidth( Float64 width ) { m_width = width > 0.0 ? width : 0.0; }
Float64 CStrokeStyle::GetWidth( void ) const { return m_width; }
void CStrokeStyle::SetJoin( TJoinStyle join ) { m_join = join; }
TJoinStyle CStrokeStyle::GetJoin( void ) const { return m_join; }
void CStrokeStyle::SetMiterLimit( Float64 limit ) { m_miterLimit = limit >= 1.0 ? limit : 1.0; }
Float64 CStrokeStyle::GetMiterLimit( void ) const { return m_miterLimit; }
void CStrokeStyle::SetCap( TCapStyle cap ) { m_cap = cap; }
TCapStyle CStrokeStyle::GetCap( void ) const { return m_cap; }

/*-------------------------------------------------------------------------*/

void
CStrokeStyle::SetDashes( const Float64* lengths, UInt32 count, Float64 offset )
{GUCEF_TRACE;

    m_dashes.clear();
    m_dashOffset = offset;
    if ( GUCEF_NULL == lengths || 0 == count )
        return;
    Float64 sum = 0.0;
    for ( UInt32 i=0; i<count; ++i )
    {
        if ( !( lengths[ i ] >= 0.0 ) )
            return;                         // a pattern with a negative value is not used
        sum += lengths[ i ];
    }
    if ( !( sum > 0.0 ) )
        return;
    // an odd number of values is repeated so that dashes and gaps alternate
    for ( UInt32 i=0; i<count; ++i )
        m_dashes.push_back( lengths[ i ] );
    if ( 1 == ( count & 1 ) )
        for ( UInt32 i=0; i<count; ++i )
            m_dashes.push_back( lengths[ i ] );
}

/*-------------------------------------------------------------------------*/

void CStrokeStyle::ClearDashes( void ) { m_dashes.clear(); m_dashOffset = 0.0; }
bool CStrokeStyle::IsDashed( void ) const { return !m_dashes.empty(); }
const GUCEF::vector< Float64 >& CStrokeStyle::GetDashes( void ) const { return m_dashes; }
Float64 CStrokeStyle::GetDashOffset( void ) const { return m_dashOffset; }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
