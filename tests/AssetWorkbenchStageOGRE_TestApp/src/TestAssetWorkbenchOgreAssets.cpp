/*
 *  AssetWorkbenchStageOGRE_TestApp: Test application for the stage backend of the asset workbench on Ogre 1.x (AssetWorkbenchStageOGRE)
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
#include <string.h>

#include <Ogre.h>

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEFIMAGE_H
#include "gucefIMAGE.h"
#define GUCEFIMAGE_H
#endif /* GUCEFIMAGE_H ? */

#ifndef GUCEF_IMAGE_CPNGIMAGECODEC_H
#include "gucefIMAGE_CPngImageCodec.h"
#define GUCEF_IMAGE_CPNGIMAGECODEC_H
#endif /* GUCEF_IMAGE_CPNGIMAGECODEC_H ? */

#include "AssetConverterLib_CAssetScene.h"

#include "TestAssetWorkbenchSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
BuildTestOgreModel( const GUCEF::ASSETCONVERTER::CAssetScene& scene, const GUCEF::CORE::CString& prefix, GUCEF::CORE::CDataNode& built )
{
    using namespace GUCEF;
    if ( scene.m_skins.empty() || scene.m_meshes.empty() || scene.m_meshes[ 0 ].subMeshes.empty() )
        return false;
    const Ogre::String name = prefix.STL_String();
    const ASSETCONVERTER::CAssetSkin& skin = scene.m_skins[ 0 ];
    Ogre::SkeletonPtr skeleton = Ogre::SkeletonManager::getSingleton().create( name + ".skeleton", Ogre::RGN_DEFAULT, true );
    for ( size_t j=0; j<skin.joints.size(); ++j )
    {
        const ASSETCONVERTER::CAssetNode& node = scene.m_nodes[ skin.joints[ j ] ];
        Ogre::Bone* bone = skeleton->createBone( node.name.STL_String(), (unsigned short) j );
        bone->setPosition( node.transform.position.x, node.transform.position.y, node.transform.position.z );
    }
    for ( size_t j=0; j<skin.joints.size(); ++j )
        for ( size_t p=0; p<skin.joints.size(); ++p )
            if ( scene.m_nodes[ skin.joints[ j ] ].parent == (Int32) skin.joints[ p ] )
                skeleton->getBone( (unsigned short) p )->addChild( skeleton->getBone( (unsigned short) j ) );
    skeleton->setBindingPose();

    const ASSETCONVERTER::CAssetSubMesh& source = scene.m_meshes[ 0 ].subMeshes[ 0 ];
    const UInt32 vertices = source.GetVertexCount();
    Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().createManual( name + ".mesh", Ogre::RGN_DEFAULT );
    Ogre::SubMesh* subMesh = mesh->createSubMesh();
    subMesh->useSharedVertices = false;
    subMesh->setMaterialName( "BaseWhite" );
    subMesh->vertexData = OGRE_NEW Ogre::VertexData();
    subMesh->vertexData->vertexCount = vertices;
    subMesh->vertexData->vertexDeclaration->addElement( 0, 0, Ogre::VET_FLOAT3, Ogre::VES_POSITION );
    subMesh->vertexData->vertexDeclaration->addElement( 0, 12, Ogre::VET_FLOAT3, Ogre::VES_NORMAL );
    Ogre::HardwareVertexBufferSharedPtr buffer = Ogre::HardwareBufferManager::getSingleton().createVertexBuffer( 24, vertices, Ogre::HBU_GPU_ONLY, true );
    GUCEF::vector< Float32 > points;
    Ogre::AxisAlignedBox bounds;
    for ( UInt32 v=0; v<vertices; ++v )
    {
        points.insert( points.end(), source.m_positions.begin() + v * 3, source.m_positions.begin() + v * 3 + 3 );
        points.insert( points.end(), source.m_normals.begin() + v * 3, source.m_normals.begin() + v * 3 + 3 );
        bounds.merge( Ogre::Vector3( source.m_positions[ v * 3 ], source.m_positions[ v * 3 + 1 ], source.m_positions[ v * 3 + 2 ] ) );
    }
    buffer->writeData( 0, points.size() * sizeof( Float32 ), &points[ 0 ], true );
    subMesh->vertexData->vertexBufferBinding->setBinding( 0, buffer );
    GUCEF::vector< UInt16 > indices( source.m_indices.begin(), source.m_indices.end() );
    subMesh->indexData->indexCount = indices.size();
    subMesh->indexData->indexBuffer = Ogre::HardwareBufferManager::getSingleton().createIndexBuffer( Ogre::HardwareIndexBuffer::IT_16BIT, indices.size(), Ogre::HBU_GPU_ONLY, true );
    subMesh->indexData->indexBuffer->writeData( 0, indices.size() * 2, &indices[ 0 ], true );
    for ( UInt32 v=0; v<vertices; ++v )
    {
        for ( UInt32 k=0; k<source.m_influencesPerVertex; ++k )
        {
            if ( !( source.m_weights[ v * source.m_influencesPerVertex + k ] > 0.0f ) )
                continue;
            Ogre::VertexBoneAssignment assignment;
            assignment.vertexIndex = v;
            assignment.boneIndex = (unsigned short) source.m_joints[ v * source.m_influencesPerVertex + k ];
            assignment.weight = source.m_weights[ v * source.m_influencesPerVertex + k ];
            subMesh->addBoneAssignment( assignment );
        }
    }
    mesh->_setBounds( bounds, false );
    mesh->_setBoundingSphereRadius( bounds.getMaximum().length() > bounds.getMinimum().length() ? bounds.getMaximum().length() : bounds.getMinimum().length() );
    mesh->_notifySkeleton( skeleton );
    mesh->load();

    built.Clear();
    built.SetAttribute( "resourceGroup", Ogre::RGN_DEFAULT );
    CORE::CDataNode* entry = built.AddChild( "mesh" );
    entry->SetAttribute( "name", prefix + ".mesh" );
    entry->SetAttribute( "mesh", "0" );
    entry->SetAttribute( "skin", "0" );
    entry->SetAttribute( "skeleton", prefix + ".skeleton" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
ReleaseTestOgreModel( const GUCEF::CORE::CDataNode& built )
{
    const GUCEF::CORE::CDataNode* entry = built.FindChild( "mesh" );
    if ( GUCEF_NULL == entry || GUCEF_NULL == Ogre::MeshManager::getSingletonPtr() )
        return;
    Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().getByName( entry->GetAttributeValue( "name" ).AsString().STL_String(), Ogre::RGN_DEFAULT );
    if ( mesh )
        Ogre::MeshManager::getSingleton().remove( mesh );
    Ogre::SkeletonPtr skeleton = Ogre::SkeletonManager::getSingleton().getByName( entry->GetAttributeValue( "skeleton" ).AsString().STL_String(), Ogre::RGN_DEFAULT );
    if ( skeleton )
        Ogre::SkeletonManager::getSingleton().remove( skeleton );
}
