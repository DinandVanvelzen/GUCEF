/*
 *  AssetConverterLib: the cloth of the scene as a gucefANIMATION definition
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

#ifndef ASSETCONVERTERLIB_CDATAFILECODEC_H
#include "AssetConverterLib_CDataFileCodec.h"
#define ASSETCONVERTERLIB_CDATAFILECODEC_H
#endif /* ASSETCONVERTERLIB_CDATAFILECODEC_H ? */

#include "AssetConverterLib_CClothConverter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CClothConverter::FileExtension = "gupcloth";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The colliders of one collider node, in the frame of the bone named after the node; the ones the solver has no shape for are left out with a warning */
void
AddColliders( const CAssetNode& node, ANIMATION::CClothDefinition::SContent& content, CConversionReport& report, const CORE::CString& source, const CORE::CString& subject )
{GUCEF_TRACE;

    for ( size_t k=0; k<node.colliders.size(); ++k )
    {
        const CAssetCollider& collider = node.colliders[ k ];
        const CORE::CString label = "collider " + ( collider.name.IsNULLOrEmpty() ? CORE::UInt64ToString( k ) : collider.name ) + " of the node " + node.name;
        if ( collider.trigger )
        {
            report.AddInfo( source, subject, label + " is a trigger: it has no physical response and is left out" );
            continue;
        }
        ANIMATION::CClothDefinition::SCollider converted;
        converted.boneName = node.name;
        switch ( collider.shape )
        {
            case COLLIDERSHAPE_BOX:
            {
                converted.shape = ANIMATION::CClothDefinition::COLLIDERSHAPE_BOX;
                for ( UInt32 i=0; i<3; ++i )
                    converted.halfExtents[ i ] = collider.halfExtents[ i ];
                break;
            }
            case COLLIDERSHAPE_SPHERE:
            {
                converted.shape = ANIMATION::CClothDefinition::COLLIDERSHAPE_SPHERE;
                converted.radius = collider.radius;
                break;
            }
            case COLLIDERSHAPE_CAPSULE:
            {
                // the height of the scene includes the caps; the cylinder between them is what the definition holds
                converted.shape = ANIMATION::CClothDefinition::COLLIDERSHAPE_CAPSULE;
                converted.radius = collider.radius;
                const Float32 cylinder = collider.height - 2.0f * collider.radius;
                converted.halfHeight = cylinder > 0.0f ? 0.5f * cylinder : 0.0f;
                break;
            }
            default:
            {
                report.AddWarning( source, subject, label + " is a " + ToString( collider.shape ) + " shape: the cloth solver collides with boxes, spheres and capsules only, the collider is left out" );
                continue;
            }
        }
        converted.position[ 0 ] = collider.transform.position.x;
        converted.position[ 1 ] = collider.transform.position.y;
        converted.position[ 2 ] = collider.transform.position.z;
        converted.rotation[ 0 ] = collider.transform.rotation.x;
        converted.rotation[ 1 ] = collider.transform.rotation.y;
        converted.rotation[ 2 ] = collider.transform.rotation.z;
        converted.rotation[ 3 ] = collider.transform.rotation.w;
        content.colliders.push_back( converted );
    }
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CClothConverter::ToDefinition( const CAssetScene& scene, UInt32 index, ANIMATION::CClothDefinition& definition, CConversionReport& report, const CORE::CString& source )
{GUCEF_TRACE;

    if ( (size_t) index >= scene.m_cloths.size() )
    {
        report.AddError( source, "cloths", "cloth " + CORE::UInt32ToString( index ) + " is not in the scene: it has " + CORE::UInt64ToString( scene.m_cloths.size() ) );
        return false;
    }
    return ToDefinition( scene.m_cloths[ index ], &scene, definition, report, source );
}

/*-------------------------------------------------------------------------*/

bool
CClothConverter::ToDefinition( const CAssetCloth& cloth, const CAssetScene* scene, ANIMATION::CClothDefinition& definition, CConversionReport& report, const CORE::CString& source )
{GUCEF_TRACE;

    const CORE::CString subject = cloth.name.IsNULLOrEmpty() ? CORE::CString( "cloth" ) : "cloth " + cloth.name;
    CORE::CString problem;
    if ( !cloth.IsValid( problem ) )
    {
        report.AddError( source, subject, problem + ": the cloth is not converted" );
        return false;
    }

    ANIMATION::CClothDefinition::SContent c;
    c.name = cloth.name;

    // the render mesh
    if ( cloth.mesh >= 0 )
    {
        if ( GUCEF_NULL == scene || (size_t) cloth.mesh >= scene->m_meshes.size() )
        {
            report.AddError( source, subject, "the render mesh " + CORE::Int32ToString( cloth.mesh ) + " of the cloth is not in the scene: the cloth is not converted" );
            return false;
        }
        const CAssetMesh& mesh = scene->m_meshes[ cloth.mesh ];
        for ( size_t s=0; s<cloth.subMeshes.size(); ++s )
        {
            if ( (size_t) cloth.subMeshes[ s ] >= mesh.subMeshes.size() )
            {
                report.AddError( source, subject, "submesh " + CORE::UInt32ToString( cloth.subMeshes[ s ] ) + " of the render mesh " + mesh.name + " is not there: the mesh has " + CORE::UInt64ToString( mesh.subMeshes.size() ) + ": the cloth is not converted" );
                return false;
            }
            c.renderSubMeshes.push_back( cloth.subMeshes[ s ] );
        }
        c.renderMesh = mesh.name;
    }

    c.simPositions = cloth.simPositions;
    c.simNormals = cloth.simNormals;
    c.simTriangles = cloth.simTriangles;
    c.simPatternPositions = cloth.simPatternPositions;
    c.simPatternTriangles = cloth.simPatternTriangles;
    c.simPatternToSim = cloth.simPatternToSim;

    // the skinning: the joints of the skin that the simulation vertices use become the bones of the definition
    c.influences = cloth.simInfluencesPerVertex;
    if ( cloth.simInfluencesPerVertex > 0 )
    {
        const CAssetSkin* skin = ( GUCEF_NULL != scene && cloth.skin >= 0 && (size_t) cloth.skin < scene->m_skins.size() ) ? &scene->m_skins[ cloth.skin ] : GUCEF_NULL;
        if ( GUCEF_NULL == skin )
        {
            report.AddError( source, subject, "the simulation vertices are skinned to the skin " + CORE::Int32ToString( cloth.skin ) + ", which the scene does not have: the cloth is not converted" );
            return false;
        }
        GUCEF::vector< UInt32 > boneOfJoint( skin->joints.size(), ANIMATION::CClothDefinition::InvalidIndex );
        c.simBones.resize( cloth.simJoints.size() );
        for ( size_t i=0; i<cloth.simJoints.size(); ++i )
        {
            const UInt32 joint = cloth.simJoints[ i ];
            if ( (size_t) joint >= skin->joints.size() || (size_t) skin->joints[ joint ] >= scene->m_nodes.size() )
            {
                report.AddError( source, subject, "a simulation vertex uses joint " + CORE::UInt32ToString( joint ) + " of the skin " + CORE::Int32ToString( cloth.skin ) + ", which the scene does not have: the cloth is not converted" );
                return false;
            }
            if ( ANIMATION::CClothDefinition::InvalidIndex == boneOfJoint[ joint ] )
            {
                boneOfJoint[ joint ] = (UInt32) c.boneNames.size();
                c.boneNames.push_back( scene->m_nodes[ skin->joints[ joint ] ].name );
            }
            c.simBones[ i ] = boneOfJoint[ joint ];
        }
        c.simWeights = cloth.simWeights;
    }

    c.tetherStarts = cloth.tetherStarts;
    c.tetherAnchors = cloth.tetherAnchors;
    c.tetherLengths = cloth.tetherLengths;

    // the render mapping
    c.isProxyMapping = CLOTHMAPPING_PROXY == cloth.mapping;
    if ( c.isProxyMapping )
    {
        c.proxyInfluences = cloth.proxyInfluences;
        c.proxyTriangles = cloth.proxyTriangles;
        c.proxyData = cloth.proxyData;
    }
    else
        c.renderToSim = cloth.renderToSim;

    for ( size_t m=0; m<cloth.weightMaps.size(); ++m )
    {
        ANIMATION::CClothDefinition::SWeightMap map;
        map.name = cloth.weightMaps[ m ].name;
        map.values = cloth.weightMaps[ m ].values;
        c.weightMaps.push_back( map );
    }
    for ( size_t p=0; p<cloth.parameters.size(); ++p )
    {
        ANIMATION::CClothDefinition::SParameter parameter;
        parameter.name = cloth.parameters[ p ].name;
        parameter.low = cloth.parameters[ p ].low;
        parameter.high = cloth.parameters[ p ].high;
        parameter.weightMap = cloth.parameters[ p ].weightMap;
        parameter.text = cloth.parameters[ p ].text;
        c.parameters.push_back( parameter );
    }

    // the colliders of the collider nodes
    for ( size_t n=0; n<cloth.colliderNodes.size(); ++n )
    {
        if ( GUCEF_NULL == scene || (size_t) cloth.colliderNodes[ n ] >= scene->m_nodes.size() )
        {
            report.AddError( source, subject, "the collider node " + CORE::UInt32ToString( cloth.colliderNodes[ n ] ) + " of the cloth is not in the scene: the cloth is not converted" );
            return false;
        }
        AddColliders( scene->m_nodes[ cloth.colliderNodes[ n ] ], c, report, source, subject );
    }

    ANIMATION::CClothDefinition converted;
    converted.SetContent( c );
    if ( !converted.IsValid( problem ) )
    {
        report.AddError( source, subject, problem + ": the converted cloth is not valid, the cloth is not converted" );
        return false;
    }
    definition = converted;
    if ( cloth.extras.HasChildren() || cloth.extras.GetAttCount() > 0 )
        report.AddInfo( source, subject, "the facts of the source that the cloth file has no field for stay in the extras of the asset" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CClothConverter::ToFile( const ANIMATION::CClothDefinition& definition, CORE::CDynamicBuffer& bytes, CConversionReport& report, const CORE::CString& source, const CORE::CString& fileName )
{GUCEF_TRACE;

    CORE::CString problem;
    if ( !definition.IsValid( problem ) )
    {
        report.AddError( source, fileName, "the cloth cannot be written: " + problem );
        return false;
    }
    if ( !CDataFileCodec::IsCodecAvailable( fileName ) )
    {
        report.AddError( source, fileName, "the cloth file \"" + fileName + "\" names no data node codec that is registered: the last extension is the codec (\"" + CDataFileCodec::GetCodecName( fileName ) + "\")" );
        return false;
    }
    CORE::CDataNode tree;
    if ( !definition.Serialize( tree ) )
    {
        report.AddError( source, fileName, "the cloth cannot be written: an array does not fit the 32 bit size of its text" );
        return false;
    }
    if ( !CDataFileCodec::ToBuffer( tree, fileName, bytes ) )
    {
        report.AddError( source, fileName, "the cloth cannot be written with the codec \"" + CDataFileCodec::GetCodecName( fileName ) + "\"" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
