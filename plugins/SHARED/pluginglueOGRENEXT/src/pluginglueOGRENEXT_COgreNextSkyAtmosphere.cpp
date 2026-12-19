/*
 *  pluginglueOGRENEXT: the look up tables of the atmosphere of a sky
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

#include <math.h>
#include "OgreGpuProgramParams.h"
#include "OgrePass.h"
#include "OgreTechnique.h"
#include "OgreTextureUnitState.h"

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MATERIAL_CSKYCONSTANTS_H
#include "gucefMATERIAL_CSkyConstants.h"
#define GUCEF_MATERIAL_CSKYCONSTANTS_H
#endif /* GUCEF_MATERIAL_CSKYCONSTANTS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADPASS_H
#include "pluginglueOGRENEXT_COgreNextQuadPass.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADPASS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADPASS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKYATMOSPHERE_H
#include "pluginglueOGRENEXT_COgreNextSkyAtmosphere.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKYATMOSPHERE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKYATMOSPHERE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float32 COgreNextSkyAtmosphere::DefaultAerialPerspectiveDistance = 32000.0f;
const Float32 COgreNextSkyAtmosphere::AltitudeStep = 0.5f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextSkyAtmosphere::COgreNextSkyAtmosphere( void )
    : m_sky()
    , m_fixedPasses()
    , m_viewPasses()
    , m_name()
    , m_altitude( 0.0f )
    , m_drawCount( 0 )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<TABLE_COUNT; ++i )
        m_tables[ i ] = GUCEF_NULL;
    m_sunDirection[ 0 ] = m_sunDirection[ 2 ] = 0.0f;
    m_sunDirection[ 1 ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

COgreNextSkyAtmosphere::~COgreNextSkyAtmosphere()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

void
COgreNextSkyAtmosphere::GetTableSize( ETable table, UInt32& width, UInt32& height )
{GUCEF_TRACE;

    static const UInt32 sizes[ TABLE_COUNT ][ 2 ] = { { 256, 64 }, { 32, 32 }, { 192, 108 }, { AerialPerspectiveSlices * 32, 32 } };
    width = sizes[ table ][ 0 ];
    height = sizes[ table ][ 1 ];
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSkyAtmosphere::Create( Ogre::SceneManager* sceneManager, const MATERIAL::CSceneLookDefinition::SSky& sky, CORE::CString& problem )
{GUCEF_TRACE;

    Destroy();
    if ( !MATERIAL::CSkyConstants::ValidateAtmosphere( sky, problem ) )
        return false;
    static UInt32 counter = 0;
    m_name = "GucefSkyAtmosphere" + CORE::ToString( ++counter );
    m_sky = sky;
    m_drawCount = 0;
    try
    {
        static const char* const textureNames[ 2 ] = { "transmittanceLut", "multiScatteringLut" };
        for ( UInt32 i=0; i<TABLE_COUNT; ++i )
        {
            UInt32 width = 0, height = 0;
            GetTableSize( (ETable) i, width, height );
            const CORE::CString name = m_name + "/" + CORE::ToString( i );
            m_tables[ i ] = COgreNextQuadTargets::MakeTexture( name, Ogre::TextureTypes::Type2D, width, height, 1, Ogre::PFG_RGBA16_FLOAT );
            const UInt32 textureCount = i < 2 ? i : 2;
            m_materials[ i ] = COgreNextQuadPass::MakeMaterial( name, "GucefAtmosphere", textureNames, textureCount, "GUCEF_ATMOSPHERE_PASS=" + CORE::ToString( i + 1 ), "GucefBloom", problem );
            if ( !m_materials[ i ] )
            {
                Destroy();
                return false;
            }
            for ( UInt32 t=0; t<textureCount; ++t )
                m_materials[ i ]->getTechnique( 0 )->getPass( 0 )->getTextureUnitState( t )->setTexture( m_tables[ t ] );
            COgreNextQuadPass::GetParameters( m_materials[ i ] )->setNamedConstant( "atmoTarget", Ogre::Vector4( (Ogre::Real) width, (Ogre::Real) height, 0.0f, 0.0f ) );
            ( i < 2 ? m_fixedPasses : m_viewPasses ).Add( m_materials[ i ], m_tables[ i ] );
        }
        if ( m_fixedPasses.Create( sceneManager, problem ) && m_viewPasses.Create( sceneManager, problem ) )
            return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = e.getFullDescription();
    }
    Destroy();
    return false;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSkyAtmosphere::Update( const Float32 sunDirection[ 3 ], Float32 cameraAltitude, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !IsCreated() )
    {
        problem = "the tables of the atmosphere are not created";
        return false;
    }
    const bool isFirst = 0 == m_drawCount;
    if ( !isFirst && fabsf( cameraAltitude - m_altitude ) < AltitudeStep && sunDirection[ 0 ] == m_sunDirection[ 0 ] && sunDirection[ 1 ] == m_sunDirection[ 1 ] && sunDirection[ 2 ] == m_sunDirection[ 2 ] )
        return true;
    for ( UInt32 i=0; i<3; ++i )
        m_sunDirection[ i ] = sunDirection[ i ];
    m_altitude = cameraAltitude;
    for ( UInt32 i=0; i<TABLE_COUNT; ++i )
        SetShaderConstants( *COgreNextQuadPass::GetParameters( m_materials[ i ] ) );
    if ( ( isFirst && !m_fixedPasses.Draw( problem ) ) || !m_viewPasses.Draw( problem ) )
        return false;
    ++m_drawCount;
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSkyAtmosphere::SetShaderConstants( Ogre::GpuProgramParameters& parameters ) const
{GUCEF_TRACE;

    Float32 constants[ MATERIAL::CSkyConstants::AtmosphereConstantCount ][ 4 ];
    MATERIAL::CSkyConstants::GetAtmosphereConstants( m_sky, m_altitude, DefaultAerialPerspectiveDistance, m_sunDirection, constants );
    for ( UInt32 i=0; i<MATERIAL::CSkyConstants::AtmosphereConstantCount; ++i )
        parameters.setNamedConstant( MATERIAL::CSkyConstants::GetAtmosphereConstantName( i ), Ogre::Vector4( constants[ i ][ 0 ], constants[ i ][ 1 ], constants[ i ][ 2 ], constants[ i ][ 3 ] ) );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSkyAtmosphere::Destroy( void )
{GUCEF_TRACE;

    m_viewPasses.Destroy();
    m_fixedPasses.Destroy();
    for ( UInt32 i=0; i<TABLE_COUNT; ++i )
    {
        m_materials[ i ].reset();
        if ( IsCreated() )
            COgreNextQuadPass::RemoveMaterial( m_name + "/" + CORE::ToString( i ) );
    }
    for ( UInt32 i=0; i<TABLE_COUNT; ++i )
        COgreNextQuadTargets::RemoveTexture( m_tables[ i ] );
    m_name.Clear();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSkyAtmosphere::IsCreated( void ) const
{GUCEF_TRACE;

    return !m_name.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

const MATERIAL::CSceneLookDefinition::SSky&
COgreNextSkyAtmosphere::GetAtmosphere( void ) const
{GUCEF_TRACE;

    return m_sky;
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
COgreNextSkyAtmosphere::GetTable( ETable table ) const
{GUCEF_TRACE;

    return m_tables[ table ];
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextSkyAtmosphere::GetDrawCount( void ) const
{GUCEF_TRACE;

    return m_drawCount;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
