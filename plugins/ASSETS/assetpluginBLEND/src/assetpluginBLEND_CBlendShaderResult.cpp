/*
 *  assetpluginBLEND: The surface that the shader nodes of a material describe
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

#include "assetpluginBLEND_CBlendShaderResult.h"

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

CBlendShaderResult::CBlendShaderResult( void )
    : m_shaderName()
    , m_isTransparentOnly( false )
    , m_normalSpace( 0 )
    , m_normalUvMap()
    , m_unsupported()
    , m_approximations()
{GUCEF_TRACE;

}

const CBlendNodeValue&
CBlendShaderResult::GetSlot( ESlot slot ) const
{GUCEF_TRACE;

    return m_slots[ slot < SLOT_COUNT ? slot : SLOT_BASECOLOR ];
}

void
CBlendShaderResult::SetSlot( ESlot slot, const CBlendNodeValue& value )
{GUCEF_TRACE;

    if ( slot < SLOT_COUNT )
        m_slots[ slot ] = value;
}

bool CBlendShaderResult::HasSlot( ESlot slot ) const { return slot < SLOT_COUNT && !m_slots[ slot ].IsNone(); }
const CORE::CString& CBlendShaderResult::GetShaderName( void ) const { return m_shaderName; }
void CBlendShaderResult::SetShaderName( const CORE::CString& name ) { m_shaderName = name; }
bool CBlendShaderResult::IsTransparentOnly( void ) const { return m_isTransparentOnly; }
void CBlendShaderResult::SetTransparentOnly( bool isTransparentOnly ) { m_isTransparentOnly = isTransparentOnly; }
Int32 CBlendShaderResult::GetNormalSpace( void ) const { return m_normalSpace; }
void CBlendShaderResult::SetNormalSpace( Int32 space ) { m_normalSpace = space; }
const CORE::CString& CBlendShaderResult::GetNormalUvMap( void ) const { return m_normalUvMap; }
void CBlendShaderResult::SetNormalUvMap( const CORE::CString& name ) { m_normalUvMap = name; }

void
CBlendShaderResult::AddUnsupported( const CORE::CString& description )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_unsupported.size(); ++i )
        if ( m_unsupported[ i ] == description )
            return;
    m_unsupported.push_back( description );
}

const CORE::CString::StringVector& CBlendShaderResult::GetUnsupported( void ) const { return m_unsupported; }

void
CBlendShaderResult::AddApproximation( const CORE::CString& description )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_approximations.size(); ++i )
        if ( m_approximations[ i ] == description )
            return;
    m_approximations.push_back( description );
}

const CORE::CString::StringVector& CBlendShaderResult::GetApproximations( void ) const { return m_approximations; }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
