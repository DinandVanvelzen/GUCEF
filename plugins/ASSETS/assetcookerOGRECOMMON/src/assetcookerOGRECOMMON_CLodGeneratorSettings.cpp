/*
 *  assetcookerOGRECOMMON: how the mesh LOD generators of the engines reduce a mesh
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

#include <algorithm>

#include "assetcookerOGRECOMMON_CLodGeneratorSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static const Float32 DefaultMinimumSaving = 0.2f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLodGeneratorSettings::CLodGeneratorSettings( void )
    : m_usesEngineGenerator( false )
    , m_simplifySettings()
    , m_problem()
    , m_preventsHoles( false )
    , m_preventsBreakingLines( false )
    , m_outsideWeight( 0.0f )
    , m_outsideWalkAngle( 0.0f )
    , m_minimumSaving( DefaultMinimumSaving )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLodGeneratorSettings::CLodGeneratorSettings( const CORE::CDataNode& lodSettings, const ASSETCONVERTER::CAssetScene& scene, const ASSETCONVERTER::CAssetMesh& mesh )
    : m_usesEngineGenerator( false )
    , m_simplifySettings()
    , m_problem()
    , m_preventsHoles( HasThinParts( scene, mesh ) )
    , m_preventsBreakingLines( false )
    , m_outsideWeight( 0.0f )
    , m_outsideWalkAngle( 0.0f )
    , m_minimumSaving( DefaultMinimumSaving )
{GUCEF_TRACE;

    const CORE::CDataNode* generator = lodSettings.FindChild( "generator" );
    if ( GUCEF_NULL == generator )
        return;
    const CORE::CVariant& holes = generator->GetAttributeValueOrChildValueByName( "preventHoles" );
    if ( !holes.IsNULLOrEmpty() && !holes.AsString().Equals( "auto", false ) )
        m_preventsHoles = holes.AsBool( m_preventsHoles );
    m_preventsBreakingLines = generator->GetAttributeValueOrChildValueByName( "preventBreakingLines" ).AsBool( false );
    m_outsideWeight = std::max( 0.0f, generator->GetAttributeValueOrChildValueByName( "outsideWeight" ).AsFloat32( 0.0f ) );
    m_outsideWalkAngle = std::min( 1.0f, std::max( -1.0f, generator->GetAttributeValueOrChildValueByName( "outsideWalkAngle" ).AsFloat32( 0.0f ) ) );
    m_minimumSaving = std::min( 1.0f, std::max( 0.0f, generator->GetAttributeValueOrChildValueByName( "minimumSaving" ).AsFloat32( DefaultMinimumSaving ) ) );

    const CORE::CString method = generator->GetAttributeValueOrChildValueByName( "method" ).AsString();
    static const char* const engineOptions[ 4 ] = { "preventHoles", "preventBreakingLines", "outsideWeight", "outsideWalkAngle" };
    for ( UInt32 o=0; o<4; ++o )
    {
        const CORE::CVariant& option = generator->GetAttributeValueOrChildValueByName( engineOptions[ o ] );
        m_usesEngineGenerator = m_usesEngineGenerator || ( !option.IsNULLOrEmpty() && !option.AsString().Equals( "auto", false ) );
    }
    if ( method.Equals( "engine", false ) )
        m_usesEngineGenerator = true;
    else
    if ( method.Equals( "simplifier", false ) )
        m_usesEngineGenerator = false;
    else
    if ( !method.IsNULLOrEmpty() && !method.Equals( "auto", false ) )
        m_problem = "the method " + method + " is not known (auto, simplifier or engine): auto is used";

    const CORE::CDataNode* simplifier = generator->FindChild( "simplifier" );
    if ( GUCEF_NULL != simplifier )
    {
        CORE::CString problem;
        if ( !m_simplifySettings.Deserialize( *simplifier, problem ) )
            m_problem = m_problem.IsNULLOrEmpty() ? problem : m_problem + "; " + problem;
    }
}

/*-------------------------------------------------------------------------*/

bool
CLodGeneratorSettings::UsesEngineGenerator( void ) const
{GUCEF_TRACE;

    return m_usesEngineGenerator;
}

/*-------------------------------------------------------------------------*/

const ASSETCONVERTER::CMeshSimplifySettings&
CLodGeneratorSettings::GetSimplifySettings( void ) const
{GUCEF_TRACE;

    return m_simplifySettings;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLodGeneratorSettings::GetProblem( void ) const
{GUCEF_TRACE;

    return m_problem;
}

/*-------------------------------------------------------------------------*/

CLodGeneratorSettings::~CLodGeneratorSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CLodGeneratorSettings::HasThinParts( const ASSETCONVERTER::CAssetScene& scene, const ASSETCONVERTER::CAssetMesh& mesh )
{GUCEF_TRACE;

    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        const Int32 material = mesh.subMeshes[ s ].m_materialIndex;
        if ( material >= 0 && (size_t) material < scene.m_materials.size() &&
             ( scene.m_materials[ (size_t) material ].m_doubleSided || ASSETCONVERTER::ALPHAMODE_MASK == scene.m_materials[ (size_t) material ].m_alphaMode ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CLodGeneratorSettings::PreventsHoles( void ) const
{GUCEF_TRACE;

    return m_preventsHoles;
}

/*-------------------------------------------------------------------------*/

bool
CLodGeneratorSettings::PreventsBreakingLines( void ) const
{GUCEF_TRACE;

    return m_preventsBreakingLines;
}

/*-------------------------------------------------------------------------*/

Float32
CLodGeneratorSettings::GetOutsideWeight( void ) const
{GUCEF_TRACE;

    return m_outsideWeight;
}

/*-------------------------------------------------------------------------*/

Float32
CLodGeneratorSettings::GetOutsideWalkAngle( void ) const
{GUCEF_TRACE;

    return m_outsideWalkAngle;
}

/*-------------------------------------------------------------------------*/

Float32
CLodGeneratorSettings::GetMinimumSaving( void ) const
{GUCEF_TRACE;

    return m_minimumSaving;
}

/*-------------------------------------------------------------------------*/

void
CLodGeneratorSettings::SelectLevels( const CLodTable::TLevelVector& levels, const CLodTable::TUInt32Vector& triangles, CLodTable::TLevelVector& kept ) const
{GUCEF_TRACE;

    kept.clear();
    if ( triangles.empty() )
        return;
    UInt32 last = triangles[ 0 ];
    for ( size_t l=0; l<levels.size() && l+1<triangles.size(); ++l )
    {
        if ( (Float32) triangles[ l+1 ] > (Float32) last * ( 1.0f - m_minimumSaving ) )
            continue;
        kept.push_back( levels[ l ] );
        last = triangles[ l+1 ];
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
