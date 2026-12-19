/*
 *  pluginglueOGRE: one triangle that covers a render target, for the passes that fill a texture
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

#include "OgreException.h"
#include "OgreHardwareBufferManager.h"
#include "OgreMatrix4.h"
#include "OgrePass.h"
#include "OgreSceneManager.h"
#include "OgreVertexIndexData.h"
#include "OgreViewport.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_CFULLSCREENTRIANGLE_H
#include "pluginglueOGRE_CFullscreenTriangle.h"
#define GUCEF_PLUGINGLUE_OGRE_CFULLSCREENTRIANGLE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CFULLSCREENTRIANGLE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFullscreenTriangle::CFullscreenTriangle( void )
    : m_vertexData( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFullscreenTriangle::~CFullscreenTriangle()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

bool
CFullscreenTriangle::Create( CORE::CString& problem )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_vertexData )
        return true;
    Ogre::HardwareBufferManager* buffers = Ogre::HardwareBufferManager::getSingletonPtr();
    if ( GUCEF_NULL == buffers )
    {
        problem = "CFullscreenTriangle: there is no hardware buffer manager (no render system)";
        return false;
    }
    try
    {
        // position xyz and texture coordinate uv, interleaved: the layout of the vertex buffer
        const float vertices[ 15 ] = { -1.0f, -1.0f, 0.0f, 0.0f,  1.0f,
                                        3.0f, -1.0f, 0.0f, 2.0f,  1.0f,
                                       -1.0f,  3.0f, 0.0f, 0.0f, -1.0f };
        m_vertexData = OGRE_NEW Ogre::VertexData();
        Ogre::VertexDeclaration* declaration = m_vertexData->vertexDeclaration;
        size_t offset = 0;
        declaration->addElement( 0, offset, Ogre::VET_FLOAT3, Ogre::VES_POSITION );
        offset += Ogre::VertexElement::getTypeSize( Ogre::VET_FLOAT3 );
        declaration->addElement( 0, offset, Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES, 0 );
        offset += Ogre::VertexElement::getTypeSize( Ogre::VET_FLOAT2 );
        Ogre::HardwareVertexBufferSharedPtr buffer = buffers->createVertexBuffer( offset, 3, Ogre::HBU_GPU_ONLY );
        buffer->writeData( 0, sizeof( vertices ), vertices, true );
        m_vertexData->vertexBufferBinding->setBinding( 0, buffer );
        m_vertexData->vertexStart = 0;
        m_vertexData->vertexCount = 3;
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "CFullscreenTriangle: the vertex buffer cannot be made: " + CORE::CString( e.getDescription() );
    }
    Destroy();
    return false;
}

/*-------------------------------------------------------------------------*/

void
CFullscreenTriangle::Destroy( void )
{GUCEF_TRACE;

    OGRE_DELETE m_vertexData;
    m_vertexData = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CFullscreenTriangle::IsCreated( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_vertexData;
}

/*-------------------------------------------------------------------------*/

void
CFullscreenTriangle::GetRenderOperation( Ogre::RenderOperation& op ) const
{GUCEF_TRACE;

    op.vertexData = m_vertexData;
    op.indexData = GUCEF_NULL;
    op.operationType = Ogre::RenderOperation::OT_TRIANGLE_LIST;
    op.useIndexes = false;
    op.srcRenderable = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CFullscreenTriangle::Draw( Ogre::SceneManager& sceneManager, Ogre::Pass& pass, Ogre::Viewport& viewport, CORE::CString& problem )
{GUCEF_TRACE;

    return Draw( sceneManager, pass, viewport, Ogre::Affine3::IDENTITY, Ogre::Matrix4::IDENTITY, problem );
}

/*-------------------------------------------------------------------------*/

bool
CFullscreenTriangle::Draw( Ogre::SceneManager& sceneManager ,
                           Ogre::Pass& pass                 ,
                           Ogre::Viewport& viewport         ,
                           const Ogre::Affine3& view        ,
                           const Ogre::Matrix4& projection  ,
                           CORE::CString& problem           )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_vertexData )
    {
        problem = "CFullscreenTriangle::Draw: the triangle is not created";
        return false;
    }
    try
    {
        Ogre::RenderOperation op;
        GetRenderOperation( op );
        sceneManager.manualRender( &op, &pass, &viewport, Ogre::Affine3::IDENTITY, view, projection, true );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "CFullscreenTriangle::Draw: " + CORE::CString( e.getDescription() );
    }
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
