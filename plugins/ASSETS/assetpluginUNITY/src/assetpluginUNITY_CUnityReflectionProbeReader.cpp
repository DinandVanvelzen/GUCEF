/*
 *  reads the ReflectionProbe components of a Unity scene into the baked reflection probes of the scene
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#include "assetpluginUNITY_CUnityReference.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#include "assetpluginUNITY_CUnityReflectionProbeReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

using namespace ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnityReflectionProbeReader::CProbeSource::CProbeSource( UInt32 node, const CORE::CDataNode& body, const CORE::CString& vfsPath )
    : m_node( node )
    , m_body( body )
    , m_vfsPath( vfsPath )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CUnityReflectionProbeReader::CProbeSource::GetNode( void ) const
{GUCEF_TRACE;

    return m_node;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode&
CUnityReflectionProbeReader::CProbeSource::GetBody( void ) const
{GUCEF_TRACE;

    return m_body;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnityReflectionProbeReader::CProbeSource::GetVfsPath( void ) const
{GUCEF_TRACE;

    return m_vfsPath;
}

/*-------------------------------------------------------------------------*/

CUnityReflectionProbeReader::CMadeProbe::CMadeProbe( void )
    : probe( -1 )
    , node( 0 )
    , mode( 0 )
    , subject()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnityReflectionProbeReader::CUnityReflectionProbeReader( CUnityProject& project )
    : m_project( project )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CUnityReflectionProbeReader::ReadProbes( const TProbeSourceVector& sources, const GUCEF::set< Int64 >& inactive, TMadeProbeVector& made )
{GUCEF_TRACE;

    CAssetScene& scene = m_project.GetScene();
    UInt32 count = 0;
    for ( TProbeSourceVector::size_type p=0; p<sources.size(); ++p )
    {
        const CProbeSource& source = sources[ p ];
        const CORE::CDataNode& body = source.GetBody();
        const UInt32 node = source.GetNode();
        const CORE::CString subject = scene.m_nodes[ node ].name + ".ReflectionProbe";
        if ( inactive.find( (Int64) node ) != inactive.end() )
        {
            m_project.Info( subject, "the probe is on an object that is not active in Unity: it is left out" );
            continue;
        }
        if ( !CUnityYamlReader::GetBool( body, "m_Enabled", true ) )
        {
            m_project.Info( subject, "the probe component is disabled in Unity: it is left out" );
            continue;
        }

        // m_Type 0 is the box; the probes of the sphere type of older editors are not read (the field that holds their radius is not verified against files)
        const Int32 type = CUnityYamlReader::GetInt32( body, "m_Type", 0 );
        if ( 0 != type )
        {
            m_project.Skip( subject, "the probe has the type " + CORE::Int32ToString( type ) + " (only the box type, 0, is read): it is left out" );
            continue;
        }

        const Int32 mode = CUnityYamlReader::GetInt32( body, "m_Mode", 0 );
        CORE::CString cubeFile;
        if ( 1 == mode )
        {
            m_project.Skip( subject, "the probe is a Realtime probe: the engine of Unity captures it while it runs, so no capture exists in the package and the runtime has no capture of the scene: it is left out" );
            continue;
        }
        if ( 2 == mode )
        {
            const CUnityReference texture = CUnityReference::Get( body, "m_CustomBakedTexture" );
            if ( texture.IsNull() )
            {
                m_project.Skip( subject, "the probe is a Custom probe without a baked texture (m_CustomBakedTexture): it has no capture, it is left out" );
                continue;
            }
            CORE::CString path;
            if ( texture.IsLocal() || texture.IsBuiltin() || !m_project.ResolveGuid( texture.guid, path ) )
            {
                m_project.Warn( subject, "the baked texture of the Custom probe is not in the package: the probe is left out" );
                continue;
            }
            m_project.AddReference( CAssetReference::KindUsesFile, path, texture.guid );
            cubeFile = path;
        }
        else
        if ( 0 != mode )
        {
            m_project.Skip( subject, "the probe has the unknown mode " + CORE::Int32ToString( mode ) + ": it is left out" );
            continue;
        }

        CAssetReflectionProbe probe;
        probe.node = (Int32) node;
        probe.shape = CAssetReflectionProbe::SHAPE_BOX;
        Float32 size[ 3 ] = { 1.0f, 1.0f, 1.0f };
        Float32 offset[ 3 ] = { 0.0f, 0.0f, 0.0f };
        CUnityYamlReader::GetComponents( body, "m_BoxSize", "xyz", size );
        CUnityYamlReader::GetComponents( body, "m_BoxOffset", "xyz", offset );
        for ( UInt32 a=0; a<3; ++a )
        {
            probe.boxExtents[ a ] = size[ a ];
            probe.boxOffset[ a ] = offset[ a ];
        }
        probe.blendDistance = CUnityYamlReader::GetFloat( body, "m_BlendDistance", 0.0f );
        probe.boxProjection = CUnityYamlReader::GetBool( body, "m_BoxProjection", false );
        probe.intensity = CUnityYamlReader::GetFloat( body, "m_IntensityMultiplier", 1.0f );
        probe.priority = CUnityYamlReader::GetInt32( body, "m_Importance", 1 );
        probe.mips = CAssetReflectionProbe::MIPS_UNITY;
        probe.prefiltered = false;
        probe.cubeFile = cubeFile;
        scene.m_bakedLighting.reflectionProbes.push_back( probe );

        CMadeProbe record;
        record.probe = (Int32) scene.m_bakedLighting.reflectionProbes.size() - 1;
        record.node = node;
        record.mode = mode;
        record.subject = subject;
        made.push_back( record );
        ++count;
        m_project.Info( subject, "the probe is a baked reflection probe of the box " + CORE::FloatToString( size[ 0 ] ) + " x " + CORE::FloatToString( size[ 1 ] ) + " x " +
                        CORE::FloatToString( size[ 2 ] ) + " m (mode " + ( 0 == mode ? "Baked" : "Custom" ) + "); the capture settings of the component (resolution, clip planes, culling mask, HDR) belong to the bake" );
    }
    return count;
}

/*-------------------------------------------------------------------------*/

namespace {

bool
IsIdentityRotation( const MATH::CTQuaternion< Float32 >& q )
{
    return fabsf( q.x ) < 1.0e-5f && fabsf( q.y ) < 1.0e-5f && fabsf( q.z ) < 1.0e-5f;
}

}

/*-------------------------------------------------------------------------*/

bool
CUnityReflectionProbeReader::Finish( const TMadeProbeVector& made )
{GUCEF_TRACE;

    CAssetScene& scene = m_project.GetScene();
    CAssetBakedLighting& baked = scene.m_bakedLighting;
    GUCEF::vector< bool > keep( baked.reflectionProbes.size(), true );
    bool allKept = true;

    for ( TMadeProbeVector::size_type m=0; m<made.size(); ++m )
    {
        const CMadeProbe& record = made[ m ];
        if ( record.probe < 0 || (size_t) record.probe >= baked.reflectionProbes.size() )
            continue;
        CAssetReflectionProbe& probe = baked.reflectionProbes[ record.probe ];
        if ( probe.cubeFile.IsNULLOrEmpty() )
        {
            m_project.Skip( record.subject, "the Baked probe has no baked capture: the lighting data of the scene names none for it (the scene is not baked, or the probe is in a prefab asset whose capture belongs to a scene): the probe is left out" );
            keep[ record.probe ] = false;
            allKept = false;
            continue;
        }

        // the box of a probe of Unity is axis aligned in world space and in world units, whatever the transform of the node
        MATH::TFloat32Transform3D world;
        if ( !MATH::TFloat32Transform3D::FromMatrix( scene.GetWorldMatrix( record.node ), world ) )
        {
            m_project.Skip( record.subject, "the hierarchy of the probe has shear: the axis aligned box of the probe in world units cannot be placed with a node, the probe is left out" );
            keep[ record.probe ] = false;
            allKept = false;
            continue;
        }
        if ( world.scale.x <= 0.0f || world.scale.y <= 0.0f || world.scale.z <= 0.0f )
        {
            m_project.Skip( record.subject, "the hierarchy of the probe mirrors an axis (a negative scale): the probe is left out" );
            keep[ record.probe ] = false;
            allKept = false;
            continue;
        }
        const bool plainRotation = IsIdentityRotation( world.rotation );
        const bool plainScale = fabsf( world.scale.x - 1.0f ) < 1.0e-5f && fabsf( world.scale.y - 1.0f ) < 1.0e-5f && fabsf( world.scale.z - 1.0f ) < 1.0e-5f;
        if ( plainRotation && plainScale )
            continue;
        if ( !plainRotation && !world.HasUniformScale( 1.0e-5f ) )
        {
            m_project.Skip( record.subject, "the hierarchy of the probe has a rotation and a non-uniform scale: a node cannot undo both, so the axis aligned box in world units cannot be placed, the probe is left out" );
            keep[ record.probe ] = false;
            allKept = false;
            continue;
        }

        const UInt32 child = scene.AddNode( scene.m_nodes[ record.node ].name + ".probe", (Int32) record.node );
        scene.m_nodes[ child ].transform.rotation = world.rotation.Conjugate();
        scene.m_nodes[ child ].transform.scale.x = 1.0f / world.scale.x;
        scene.m_nodes[ child ].transform.scale.y = 1.0f / world.scale.y;
        scene.m_nodes[ child ].transform.scale.z = 1.0f / world.scale.z;
        probe.node = (Int32) child;
        m_project.Approximate( record.subject, "the rotation and the scale of the transform of a probe have no effect in Unity (the box is axis aligned in world units): the probe sits on the child node " +
                               scene.m_nodes[ child ].name + " that undoes them; that behaviour of Unity is not measured here" );
    }

    if ( !allKept )
    {
        CAssetReflectionProbe::TReflectionProbeVector kept;
        for ( size_t r=0; r<baked.reflectionProbes.size(); ++r )
            if ( keep[ r ] )
                kept.push_back( baked.reflectionProbes[ r ] );
        baked.reflectionProbes = kept;
    }
    if ( !baked.reflectionProbes.empty() && baked.source.IsNULLOrEmpty() )
        baked.source = "unity";
    return allKept;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
