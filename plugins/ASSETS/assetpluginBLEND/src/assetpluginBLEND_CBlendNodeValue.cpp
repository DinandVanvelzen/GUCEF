/*
 *  assetpluginBLEND: The value of a socket of a node tree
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
//      INCLUDES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "assetpluginBLEND_CBlendNodeValue.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

CBlendNodeValue::CBlendNodeValue( void )
    : m_kind( KIND_NONE )
    , m_constantCount( 0 )
    , m_imageNode()
    , m_imageChannel( -1 )
    , m_scale( 1.0f )
    , m_bias( 0.0f )
    , m_hasTint( false )
    , m_mappingNode()
    , m_uvMapName()
    , m_hasOtherCoordinates( false )
    , m_unsupportedNode()
    , m_approximation()
{GUCEF_TRACE;

    for ( UInt32 i=0; i<4; ++i )
    {
        m_constant[ i ] = 0.0f;
        m_tint[ i ] = 1.0f;
    }
}

CBlendNodeValue::EKind CBlendNodeValue::GetKind( void ) const { return m_kind; }
bool CBlendNodeValue::IsNone( void ) const { return KIND_NONE == m_kind; }
bool CBlendNodeValue::IsConstant( void ) const { return KIND_CONSTANT == m_kind; }
bool CBlendNodeValue::IsImage( void ) const { return KIND_IMAGE == m_kind; }
bool CBlendNodeValue::IsUnsupported( void ) const { return KIND_UNSUPPORTED == m_kind; }

void
CBlendNodeValue::SetConstant( const Float32* values, UInt32 count )
{GUCEF_TRACE;

    m_kind = KIND_CONSTANT;
    m_constantCount = count > 4 ? 4 : count;
    for ( UInt32 i=0; i<m_constantCount; ++i )
        m_constant[ i ] = values[ i ];
}

void
CBlendNodeValue::SetConstant( Float32 value )
{GUCEF_TRACE;

    SetConstant( &value, 1 );
}

UInt32 CBlendNodeValue::GetConstantCount( void ) const { return m_constantCount; }

Float32
CBlendNodeValue::GetConstant( UInt32 index ) const
{GUCEF_TRACE;

    if ( 0 == m_constantCount )
        return 0.0f;
    return m_constant[ index < m_constantCount ? index : ( 1 == m_constantCount ? 0 : m_constantCount - 1 ) ];
}

void
CBlendNodeValue::SetImage( const CBlendStructView& imageNode, Int32 channel )
{GUCEF_TRACE;

    m_kind = KIND_IMAGE;
    m_imageNode = imageNode;
    m_imageChannel = channel;
}

const CBlendStructView& CBlendNodeValue::GetImageNode( void ) const { return m_imageNode; }
Int32 CBlendNodeValue::GetImageChannel( void ) const { return m_imageChannel; }
void CBlendNodeValue::SetImageChannel( Int32 channel ) { m_imageChannel = channel; }
Float32 CBlendNodeValue::GetScale( void ) const { return m_scale; }
Float32 CBlendNodeValue::GetBias( void ) const { return m_bias; }
void CBlendNodeValue::SetScaleBias( Float32 scale, Float32 bias ) { m_scale = scale; m_bias = bias; }
bool CBlendNodeValue::IsIdentityScaleBias( void ) const { return 1.0f == m_scale && 0.0f == m_bias; }
Float32 CBlendNodeValue::GetTint( UInt32 index ) const { return index < 4 ? m_tint[ index ] : 1.0f; }
bool CBlendNodeValue::HasTint( void ) const { return m_hasTint; }

void
CBlendNodeValue::SetTint( const Float32* rgba )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<4; ++i )
        m_tint[ i ] = rgba[ i ];
    m_hasTint = true;
}

const CBlendStructView& CBlendNodeValue::GetMappingNode( void ) const { return m_mappingNode; }
void CBlendNodeValue::SetMappingNode( const CBlendStructView& node ) { m_mappingNode = node; }
const CORE::CString& CBlendNodeValue::GetUvMapName( void ) const { return m_uvMapName; }
void CBlendNodeValue::SetUvMapName( const CORE::CString& name ) { m_uvMapName = name; }
bool CBlendNodeValue::HasOtherCoordinates( void ) const { return m_hasOtherCoordinates; }
void CBlendNodeValue::SetHasOtherCoordinates( bool isOther ) { m_hasOtherCoordinates = isOther; }

void
CBlendNodeValue::SetUnsupported( const CORE::CString& nodeName )
{GUCEF_TRACE;

    m_kind = KIND_UNSUPPORTED;
    m_unsupportedNode = nodeName;
}

const CORE::CString& CBlendNodeValue::GetUnsupportedNode( void ) const { return m_unsupportedNode; }
const CORE::CString& CBlendNodeValue::GetApproximation( void ) const { return m_approximation; }
void CBlendNodeValue::SetApproximation( const CORE::CString& note ) { m_approximation = note; }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
