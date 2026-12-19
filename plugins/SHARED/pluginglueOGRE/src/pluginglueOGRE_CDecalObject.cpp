/*
 *  pluginglueOGRE: one decal as geometry: the receiver triangles clipped to the box of the decal, drawn over the receiver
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

#include "OgreCamera.h"
#include "OgreException.h"
#include "OgreHardwareBufferManager.h"
#include "OgreMaterialManager.h"
#include "OgreMatrix4.h"
#include "OgreNode.h"
#include "OgrePass.h"
#include "OgreRenderOperation.h"
#include "OgreRenderQueue.h"
#include "OgreRoot.h"
#include "OgreTechnique.h"
#include "OgreTimer.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CDECALOBJECT_H
#include "pluginglueOGRE_CDecalObject.h"
#define GUCEF_PLUGINGLUE_OGRE_CDECALOBJECT_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CDECALOBJECT_H ? */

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Floats per vertex of the first buffer: position 3, normal 3, tangent 4, decal texture coordinate 2, receiver texture coordinate 2 */
const UInt32 FloatsPerVertex = 14;

/** The change of the fade below which the colours are not written again */
const Float32 FadeStep = 1.0f / 512.0f;

/*-------------------------------------------------------------------------*/

Float32
Saturate( Float32 v )
{GUCEF_TRACE;

    return v < 0.0f ? 0.0f : ( v > 1.0f ? 1.0f : v );
}

/*-------------------------------------------------------------------------*/

/** The pass states a decal needs, where the decal material leaves them at the defaults of a pass */
void
PrepareDecalPass( Ogre::Pass& pass )
{GUCEF_TRACE;

    pass.setVertexColourTracking( pass.getVertexColourTracking() | Ogre::TVC_DIFFUSE );
    pass.setDepthWriteEnabled( false );
    if ( Ogre::CMPF_LESS_EQUAL != pass.getDepthFunction() && Ogre::CMPF_LESS != pass.getDepthFunction() )
        pass.setDepthFunction( Ogre::CMPF_LESS_EQUAL );
    if ( 0.0f == pass.getDepthBiasConstant() && 0.0f == pass.getDepthBiasSlopeScale() )
        pass.setDepthBias( 1.0f, 1.0f );
    if ( Ogre::SBF_ONE == pass.getSourceBlendFactor() && Ogre::SBF_ZERO == pass.getDestBlendFactor() )
        pass.setSceneBlending( Ogre::SBT_TRANSPARENT_ALPHA );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Ogre::String&
CDecalObject::GetMovableTypeName( void )
{GUCEF_TRACE;

    static const Ogre::String movableType = "GucefDecal";
    return movableType;
}

/*-------------------------------------------------------------------------*/

CDecalObject::CDecalObject( const CORE::CString& name )
    : Ogre::MovableObject( name.STL_String() )
    , Ogre::Renderable()
    , m_materialName()
    , m_resourceGroup()
    , m_material()
    , m_bounds()
    , m_vertexData( GUCEF_NULL )
    , m_indexData( GUCEF_NULL )
    , m_vertexAlphas()
    , m_triangleCount( 0 )
    , m_sortOrder( 0 )
    , m_fade( 1.0f )
    , m_appliedFade( 1.0f )
    , m_fadeScreenSize( 0.0f )
    , m_fadeStartDelay( 0.0f )
    , m_fadeDuration( 0.0f )
    , m_drawDistance( 0.0f )
    , m_drawFadeScale( 1.0f )
    , m_startMilliseconds( 0 )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<4; ++i )
        m_materialColour[ i ] = 1.0f;
    setRenderQueueGroup( (Ogre::uint8) ( Ogre::RENDER_QUEUE_MAIN + 1 ) );
    setCastShadows( false );
}

/*-------------------------------------------------------------------------*/

CDecalObject::~CDecalObject()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

bool
CDecalObject::SetGeometry( const CDecalClipper::TVertexVector& vertices, const CDecalClipper::TIndexVector& indices,
                           const CORE::CString& materialName, const CORE::CString& resourceGroup, Int32 sortOrder, CORE::CString& problem )
{GUCEF_TRACE;

    Destroy();
    if ( vertices.empty() || indices.empty() || 0 != indices.size() % 3 )
    {
        problem = "CDecalObject::SetGeometry: no triangles";
        return false;
    }
    for ( size_t i=0; i<indices.size(); ++i )
    {
        if ( indices[ i ] >= vertices.size() )
        {
            problem = "CDecalObject::SetGeometry: an index is beyond the vertices";
            return false;
        }
    }
    try
    {
        Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().getByName( materialName.STL_String(), resourceGroup.STL_String() );
        if ( !material )
        {
            problem = "CDecalObject::SetGeometry: the material " + materialName + " is not in the resource group " + resourceGroup;
            return false;
        }
        material->load();
        for ( UInt16 t=0; t<material->getNumTechniques(); ++t )
            for ( UInt16 p=0; p<material->getTechnique( t )->getNumPasses(); ++p )
                PrepareDecalPass( *material->getTechnique( t )->getPass( p ) );
        if ( 0 < material->getNumTechniques() && 0 < material->getTechnique( 0 )->getNumPasses() )
        {
            const Ogre::ColourValue& diffuse = material->getTechnique( 0 )->getPass( 0 )->getDiffuse();
            m_materialColour[ 0 ] = diffuse.r;
            m_materialColour[ 1 ] = diffuse.g;
            m_materialColour[ 2 ] = diffuse.b;
            m_materialColour[ 3 ] = diffuse.a;
        }

        Ogre::HardwareBufferManager& buffers = Ogre::HardwareBufferManager::getSingleton();
        m_vertexData = OGRE_NEW Ogre::VertexData();
        m_vertexData->vertexStart = 0;
        m_vertexData->vertexCount = vertices.size();
        Ogre::VertexDeclaration* declaration = m_vertexData->vertexDeclaration;
        size_t offset = 0;
        offset += declaration->addElement( 0, offset, Ogre::VET_FLOAT3, Ogre::VES_POSITION ).getSize();
        offset += declaration->addElement( 0, offset, Ogre::VET_FLOAT3, Ogre::VES_NORMAL ).getSize();
        offset += declaration->addElement( 0, offset, Ogre::VET_FLOAT4, Ogre::VES_TANGENT ).getSize();
        offset += declaration->addElement( 0, offset, Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES, 0 ).getSize();
        declaration->addElement( 0, offset, Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES, 1 );
        declaration->addElement( 1, 0, Ogre::VET_UBYTE4_NORM, Ogre::VES_DIFFUSE );

        GUCEF::vector< Float32 > data( vertices.size() * FloatsPerVertex );
        m_vertexAlphas.resize( vertices.size() );
        m_bounds.setNull();
        for ( size_t v=0; v<vertices.size(); ++v )
        {
            const CDecalClipper::SVertex& vertex = vertices[ v ];
            Float32* out = &data[ v * FloatsPerVertex ];
            for ( UInt32 i=0; i<3; ++i )
            {
                out[ i ] = vertex.position[ i ];
                out[ 3 + i ] = vertex.normal[ i ];
            }
            for ( UInt32 i=0; i<4; ++i )
                out[ 6 + i ] = vertex.tangent[ i ];
            out[ 10 ] = vertex.decalUv[ 0 ];
            out[ 11 ] = vertex.decalUv[ 1 ];
            out[ 12 ] = vertex.uv0[ 0 ];
            out[ 13 ] = vertex.uv0[ 1 ];
            m_vertexAlphas[ v ] = vertex.alpha;
            m_bounds.merge( Ogre::Vector3( vertex.position[ 0 ], vertex.position[ 1 ], vertex.position[ 2 ] ) );
        }
        Ogre::HardwareVertexBufferSharedPtr geometry = buffers.createVertexBuffer( FloatsPerVertex * sizeof( Float32 ), vertices.size(), Ogre::HBU_GPU_ONLY );
        geometry->writeData( 0, geometry->getSizeInBytes(), &data[ 0 ], true );
        m_vertexData->vertexBufferBinding->setBinding( 0, geometry );
        Ogre::HardwareVertexBufferSharedPtr colours = buffers.createVertexBuffer( 4, vertices.size(), Ogre::HBU_CPU_TO_GPU );
        m_vertexData->vertexBufferBinding->setBinding( 1, colours );

        const bool is32 = vertices.size() > 65535;
        m_indexData = OGRE_NEW Ogre::IndexData();
        m_indexData->indexStart = 0;
        m_indexData->indexCount = indices.size();
        m_indexData->indexBuffer = buffers.createIndexBuffer( is32 ? Ogre::HardwareIndexBuffer::IT_32BIT : Ogre::HardwareIndexBuffer::IT_16BIT,
                                                              indices.size(), Ogre::HBU_GPU_ONLY );
        if ( is32 )
        {
            m_indexData->indexBuffer->writeData( 0, m_indexData->indexBuffer->getSizeInBytes(), &indices[ 0 ], true );
        }
        else
        {
            GUCEF::vector< UInt16 > shortIndices( indices.size() );
            for ( size_t i=0; i<indices.size(); ++i )
                shortIndices[ i ] = (UInt16) indices[ i ];
            m_indexData->indexBuffer->writeData( 0, m_indexData->indexBuffer->getSizeInBytes(), &shortIndices[ 0 ], true );
        }

        m_material = material;
        m_materialName = materialName;
        m_resourceGroup = resourceGroup;
        m_sortOrder = sortOrder;
        m_triangleCount = (UInt32) ( indices.size() / 3 );
        m_startMilliseconds = Ogre::Root::getSingletonPtr() != GUCEF_NULL ? (UInt64) Ogre::Root::getSingleton().getTimer()->getMilliseconds() : 0;
        WriteColours( m_fade );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "CDecalObject::SetGeometry: " + CORE::CString( e.getDescription() );
    }
    Destroy();
    return false;
}

/*-------------------------------------------------------------------------*/

void
CDecalObject::WriteColours( Float32 fade )
{GUCEF_TRACE;

    m_appliedFade = fade;
    if ( GUCEF_NULL == m_vertexData )
        return;
    Ogre::HardwareVertexBufferSharedPtr colours = m_vertexData->vertexBufferBinding->getBuffer( 1 );
    GUCEF::vector< UInt8 > bytes( m_vertexAlphas.size() * 4 );
    UInt8 rgb[ 3 ];
    for ( UInt32 i=0; i<3; ++i )
        rgb[ i ] = (UInt8) ( Saturate( m_materialColour[ i ] ) * 255.0f + 0.5f );
    for ( size_t v=0; v<m_vertexAlphas.size(); ++v )
    {
        bytes[ v * 4 + 0 ] = rgb[ 0 ];
        bytes[ v * 4 + 1 ] = rgb[ 1 ];
        bytes[ v * 4 + 2 ] = rgb[ 2 ];
        bytes[ v * 4 + 3 ] = (UInt8) ( Saturate( m_materialColour[ 3 ] * m_vertexAlphas[ v ] * fade ) * 255.0f + 0.5f );
    }
    colours->writeData( 0, colours->getSizeInBytes(), &bytes[ 0 ], true );
}

/*-------------------------------------------------------------------------*/

void
CDecalObject::SetFade( Float32 fade )
{GUCEF_TRACE;

    m_fade = Saturate( fade );
    WriteColours( m_fade );
}

/*-------------------------------------------------------------------------*/

Float32
CDecalObject::GetFade( void ) const
{GUCEF_TRACE;

    return m_fade;
}

/*-------------------------------------------------------------------------*/

void
CDecalObject::SetFadeParameters( Float32 screenSize, Float32 startDelay, Float32 duration, Float32 drawDistance, Float32 fadeScale )
{GUCEF_TRACE;

    m_fadeScreenSize = screenSize > 0.0f ? screenSize : 0.0f;
    m_fadeStartDelay = startDelay > 0.0f ? startDelay : 0.0f;
    m_fadeDuration = duration > 0.0f ? duration : 0.0f;
    m_drawDistance = drawDistance > 0.0f ? drawDistance : 0.0f;
    m_drawFadeScale = Saturate( fadeScale );
}

/*-------------------------------------------------------------------------*/

Float32
CDecalObject::GetAppliedFade( void ) const
{GUCEF_TRACE;

    return m_appliedFade;
}

/*-------------------------------------------------------------------------*/

void
CDecalObject::_notifyCurrentCamera( Ogre::Camera* camera )
{GUCEF_TRACE;

    Ogre::MovableObject::_notifyCurrentCamera( camera );
    if ( GUCEF_NULL == camera || GUCEF_NULL == m_vertexData )
        return;

    Float32 fade = m_fade;
    const Ogre::AxisAlignedBox& world = getWorldBoundingBox( true );
    if ( ( 0.0f < m_fadeScreenSize || 0.0f < m_drawDistance ) && world.isFinite() )
    {
        const Ogre::Vector3 eye = camera->getLodCamera()->getDerivedPosition();
        const Float32 distance = (Float32) eye.distance( world.getCenter() );
        if ( 0.0f < m_drawDistance )
        {
            const Float32 start = m_drawDistance * m_drawFadeScale;
            fade *= m_drawDistance > start ? Saturate( ( m_drawDistance - distance ) / ( m_drawDistance - start ) ) : ( distance < m_drawDistance ? 1.0f : 0.0f );
        }
        if ( 0.0f < m_fadeScreenSize )
        {
            const Float32 radius = (Float32) world.getHalfSize().length();
            const Float32 tanHalf = (Float32) tan( 0.5 * camera->getFOVy().valueRadians() );
            const Float32 screenSize = distance > 0.0f ? radius / ( distance * tanHalf ) : 1.0e9f;
            fade *= Saturate( ( screenSize - 0.5f * m_fadeScreenSize ) / ( 0.5f * m_fadeScreenSize ) );
        }
    }
    if ( 0.0f < m_fadeDuration && GUCEF_NULL != Ogre::Root::getSingletonPtr() )
    {
        const Float32 seconds = (Float32) ( (UInt64) Ogre::Root::getSingleton().getTimer()->getMilliseconds() - m_startMilliseconds ) / 1000.0f;
        fade *= 1.0f - Saturate( ( seconds - m_fadeStartDelay ) / m_fadeDuration );
    }
    if ( fabs( fade - m_appliedFade ) > FadeStep || ( 0.0f == fade ) != ( 0.0f == m_appliedFade ) )
        WriteColours( fade );
}

/*-------------------------------------------------------------------------*/

UInt32
CDecalObject::GetTriangleCount( void ) const
{GUCEF_TRACE;

    return m_triangleCount;
}

/*-------------------------------------------------------------------------*/

Int32
CDecalObject::GetSortOrder( void ) const
{GUCEF_TRACE;

    return m_sortOrder;
}

/*-------------------------------------------------------------------------*/

void
CDecalObject::Destroy( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_vertexData )
    {
        OGRE_DELETE m_vertexData;
        m_vertexData = GUCEF_NULL;
    }
    if ( GUCEF_NULL != m_indexData )
    {
        OGRE_DELETE m_indexData;
        m_indexData = GUCEF_NULL;
    }
    m_vertexAlphas.clear();
    m_material.reset();
    m_bounds.setNull();
    m_triangleCount = 0;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CDecalObject::getMovableType( void ) const
{GUCEF_TRACE;

    return GetMovableTypeName();
}

/*-------------------------------------------------------------------------*/

const Ogre::AxisAlignedBox&
CDecalObject::getBoundingBox( void ) const
{GUCEF_TRACE;

    return m_bounds;
}

/*-------------------------------------------------------------------------*/

Ogre::Real
CDecalObject::getBoundingRadius( void ) const
{GUCEF_TRACE;

    if ( !m_bounds.isFinite() )
        return 0;
    const Ogre::Vector3& minimum = m_bounds.getMinimum();
    const Ogre::Vector3& maximum = m_bounds.getMaximum();
    return std::max( minimum.length(), maximum.length() );
}

/*-------------------------------------------------------------------------*/

void
CDecalObject::_updateRenderQueue( Ogre::RenderQueue* queue )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_vertexData || !m_material || 0.0f == m_appliedFade )
        return;
    queue->addRenderable( this, mRenderQueueID, mRenderQueuePriority );
}

/*-------------------------------------------------------------------------*/

void
CDecalObject::visitRenderables( Ogre::Renderable::Visitor* visitor, bool debugRenderables )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_vertexData )
        visitor->visit( this, 0, false );
}

/*-------------------------------------------------------------------------*/

const Ogre::MaterialPtr&
CDecalObject::getMaterial( void ) const
{GUCEF_TRACE;

    return m_material;
}

/*-------------------------------------------------------------------------*/

void
CDecalObject::getRenderOperation( Ogre::RenderOperation& op )
{GUCEF_TRACE;

    op.operationType = Ogre::RenderOperation::OT_TRIANGLE_LIST;
    op.vertexData = m_vertexData;
    op.indexData = m_indexData;
    op.useIndexes = true;
}

/*-------------------------------------------------------------------------*/

void
CDecalObject::getWorldTransforms( Ogre::Matrix4* xform ) const
{GUCEF_TRACE;

    *xform = _getParentNodeFullTransform();
}

/*-------------------------------------------------------------------------*/

Ogre::Real
CDecalObject::getSquaredViewDepth( const Ogre::Camera* cam ) const
{GUCEF_TRACE;

    const Ogre::Node* node = getParentNode();
    if ( GUCEF_NULL == node || GUCEF_NULL == cam )
        return 0;
    return node->getSquaredViewDepth( cam );
}

/*-------------------------------------------------------------------------*/

const Ogre::LightList&
CDecalObject::getLights( void ) const
{GUCEF_TRACE;

    return queryLights();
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
