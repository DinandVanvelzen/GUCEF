/*
 *  AssetWorkbenchStageOGRENEXT: a set of line segments of the stage of the cook target ogrenext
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

#include <OgreRoot.h>
#include <OgreException.h>
#include <OgreRenderSystem.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreManualObject2.h>
#include <Vao/OgreVaoManager.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef ASSETWORKBENCHLIB_CSHOWCASEVIEW_H
#include "AssetWorkbenchLib_CShowcaseView.h"
#define ASSETWORKBENCHLIB_CSHOWCASEVIEW_H
#endif /* ASSETWORKBENCHLIB_CSHOWCASEVIEW_H ? */

#include "pluginglueOGRENEXT_COgreNextRenderContextScope.h"

#include "AssetWorkbenchStageOGRENEXT_COgreNextWorkbenchDatablocks.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageLineSet.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

using namespace ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextStageLineSet::COgreNextStageLineSet( CIWorkbenchStage& stage, Ogre::SceneManager* sceneManager, Ogre::SceneNode* parentNode,
                                              const CORE::CString& name, const CORE::CString& datablockName, EStageVisibilityKind kind )
    : CIStageLineSet()
    , m_stage( stage )
    , m_sceneManager( sceneManager )
    , m_node( GUCEF_NULL )
    , m_object( GUCEF_NULL )
    , m_name( name )
    , m_datablockName( datablockName )
    , m_kind( kind )
    , m_vertexCount( 0 )
    , m_writtenFrame( 0 )
    , m_bufferCreations( 0 )
    , m_letterHeight( 0.0f )
    , m_hasSection( false )
    , m_visible( true )
    , m_readable( true )
{GUCEF_TRACE;

    m_center[ 0 ] = m_center[ 1 ] = m_center[ 2 ] = 0.0f;
    if ( GUCEF_NULL == sceneManager )
        return;

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;
    try
    {
        Ogre::SceneNode* parent = GUCEF_NULL != parentNode ? parentNode : sceneManager->getRootSceneNode();
        m_node = parent->createChildSceneNode();
        m_object = sceneManager->createManualObject( Ogre::SCENE_DYNAMIC );
        m_object->setCastShadows( false );
        m_object->setQueryFlags( 0 );
        m_object->setVisibilityFlags( (Ogre::uint32) m_kind );
        m_node->attachObject( m_object );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageLineSet: The line set " << m_name << " cannot be made: " << e.getFullDescription() );
        Shutdown();
    }
}

/*-------------------------------------------------------------------------*/

COgreNextStageLineSet::~COgreNextStageLineSet()
{GUCEF_TRACE;

    Shutdown();
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageLineSet::Shutdown( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sceneManager )
        return;

    if ( GUCEF_NULL != Ogre::Root::getSingletonPtr() )
    {
        PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;
        try
        {
            if ( GUCEF_NULL != m_object )
                m_sceneManager->destroyManualObject( m_object );
            if ( GUCEF_NULL != m_node && GUCEF_NULL != m_node->getParentSceneNode() )
                m_node->getParentSceneNode()->removeAndDestroyChild( m_node );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageLineSet: The line set " << m_name << " cannot be taken out of the scene: " << e.getFullDescription() );
        }
    }
    m_object = GUCEF_NULL;
    m_node = GUCEF_NULL;
    m_sceneManager = GUCEF_NULL;
    m_hasSection = false;
    m_vertexCount = 0;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageLineSet::GetFrameCount( void ) const
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    Ogre::RenderSystem* renderSystem = GUCEF_NULL != root ? root->getRenderSystem() : GUCEF_NULL;
    Ogre::VaoManager* vaoManager = GUCEF_NULL != renderSystem ? renderSystem->getVaoManager() : GUCEF_NULL;
    return GUCEF_NULL != vaoManager ? (UInt32) vaoManager->getFrameCount() : 0;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageLineSet::ApplyVisibility( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_object )
        m_object->setVisible( IsDrawn() );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageLineSet::IsValid( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_object;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
COgreNextStageLineSet::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageLineSet::GetVisible( void ) const
{GUCEF_TRACE;

    return m_visible;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageLineSet::IsDrawn( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_object && m_visible && m_readable && m_vertexCount > 0;
}

/*-------------------------------------------------------------------------*/

EStageVisibilityKind
COgreNextStageLineSet::GetVisibilityKind( void ) const
{GUCEF_TRACE;

    return m_kind;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageLineSet::GetVertexCount( void ) const
{GUCEF_TRACE;

    return m_vertexCount;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextStageLineSet::GetBufferCreationCount( void ) const
{GUCEF_TRACE;

    return m_bufferCreations;
}

/*-------------------------------------------------------------------------*/

Ogre::ManualObject*
COgreNextStageLineSet::GetManualObject( void ) const
{GUCEF_TRACE;

    return m_object;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageLineSet::SetLines( const TStageLineVertexVector& lines )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_object )
        return;

    // two consecutive vertices make one segment: a vertex without a partner is left out
    const UInt32 count = (UInt32) ( lines.size() & ~(size_t) 1 );
    if ( 0 == count )
    {
        Clear();
        return;
    }

    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;
    try
    {
        const UInt32 frame = GetFrameCount();
        const bool update = m_hasSection && count == m_vertexCount && frame != m_writtenFrame && 1 == m_object->getNumSections();
        if ( update )
        {
            m_object->beginUpdate( 0 );
        }
        else
        {
            m_object->clear();
            m_object->estimateVertexCount( count );
            m_object->estimateIndexCount( count );
            m_object->begin( m_datablockName.STL_String(), Ogre::OT_LINE_LIST );
            ++m_bufferCreations;
        }

        Float32 low[ 3 ] = { lines[ 0 ].x, lines[ 0 ].y, lines[ 0 ].z };
        Float32 high[ 3 ] = { lines[ 0 ].x, lines[ 0 ].y, lines[ 0 ].z };
        for ( UInt32 v=0; v<count; ++v )
        {
            const SStageLineVertex& vertex = lines[ v ];
            m_object->position( vertex.x, vertex.y, vertex.z );
            m_object->colour( COgreNextWorkbenchDatablocks::FromDisplay( vertex.r, vertex.g, vertex.b ) );
            if ( vertex.x < low[ 0 ] ) low[ 0 ] = vertex.x;
            if ( vertex.y < low[ 1 ] ) low[ 1 ] = vertex.y;
            if ( vertex.z < low[ 2 ] ) low[ 2 ] = vertex.z;
            if ( vertex.x > high[ 0 ] ) high[ 0 ] = vertex.x;
            if ( vertex.y > high[ 1 ] ) high[ 1 ] = vertex.y;
            if ( vertex.z > high[ 2 ] ) high[ 2 ] = vertex.z;
        }
        // the buffers of an update are the ones of another frame in flight: the indices are written every time
        for ( UInt32 v=0; v<count; ++v )
            m_object->index( v );
        m_object->end();

        m_hasSection = true;
        m_vertexCount = count;
        m_writtenFrame = frame;
        for ( UInt32 i=0; i<3; ++i )
            m_center[ i ] = 0.5f * ( low[ i ] + high[ i ] );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageLineSet: The lines of the set " << m_name << " cannot be written: " << e.getFullDescription() );
        m_hasSection = false;
        m_vertexCount = 0;
    }
    ApplyVisibility();
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageLineSet::Clear( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_object )
        return;
    PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;
    try
    {
        m_object->clear();
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageLineSet: The set " << m_name << " cannot be cleared: " << e.getFullDescription() );
    }
    m_hasSection = false;
    m_vertexCount = 0;
    ApplyVisibility();
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageLineSet::SetVisible( bool visible )
{GUCEF_TRACE;

    m_visible = visible;
    ApplyVisibility();
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageLineSet::SetVisibilityKind( EStageVisibilityKind kind )
{GUCEF_TRACE;

    m_kind = kind;
    if ( GUCEF_NULL != m_object )
        m_object->setVisibilityFlags( (Ogre::uint32) kind );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageLineSet::SetLetterFade( Float32 letterHeight )
{GUCEF_TRACE;

    m_letterHeight = letterHeight > 0.0f ? letterHeight : 0.0f;
    if ( m_letterHeight <= 0.0f && !m_readable )
    {
        m_readable = true;
        ApplyVisibility();
        m_stage.MarkDirty();
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageLineSet::ApplyLetterFade( const Float32 cameraPosition[ 3 ], bool orthographic, Float32 fieldOfViewDegrees, Float32 orthoHeight, UInt32 viewHeightInPixels )
{GUCEF_TRACE;

    if ( m_letterHeight <= 0.0f || GUCEF_NULL == m_object || GUCEF_NULL == m_node )
        return;

    Float32 pixels = 0.0f;
    if ( orthographic )
    {
        pixels = orthoHeight > 0.0f ? m_letterHeight / orthoHeight * (Float32) viewHeightInPixels : 0.0f;
    }
    else
    {
        const Ogre::Vector3 centre = m_node->_getFullTransformUpdated() * Ogre::Vector3( m_center[ 0 ], m_center[ 1 ], m_center[ 2 ] );
        const Ogre::Vector3 offset = centre - Ogre::Vector3( cameraPosition[ 0 ], cameraPosition[ 1 ], cameraPosition[ 2 ] );
        pixels = CShowcaseView::GetLabelPixelHeight( m_letterHeight, offset.length(), fieldOfViewDegrees, viewHeightInPixels );
    }
    const bool readable = CShowcaseView::IsLabelReadable( pixels );
    if ( readable != m_readable )
    {
        m_readable = readable;
        ApplyVisibility();
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
