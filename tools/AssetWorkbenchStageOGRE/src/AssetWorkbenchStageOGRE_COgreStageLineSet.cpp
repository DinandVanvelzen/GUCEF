/*
 *  AssetWorkbenchStageOGRE: a set of line segments on an Ogre manual object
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

#ifndef ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H
#include "AssetWorkbenchStageOGRE_COgreWorkbenchStage.h"
#define ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H ? */

#include "AssetWorkbenchStageOGRE_COgreStageLineSet.h"

#include <OgreCamera.h>
#include <OgreViewport.h>
#include <OgreRoot.h>

#ifndef ASSETWORKBENCHLIB_CSHOWCASEVIEW_H
#include "AssetWorkbenchLib_CShowcaseView.h"
#define ASSETWORKBENCHLIB_CSHOWCASEVIEW_H
#endif /* ASSETWORKBENCHLIB_CSHOWCASEVIEW_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#include "pluginglueOGRE_COgreRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

using namespace ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Hides the letters while they are too small to read (the camera is far away), before every drawing of the camera */
class COgreStageLineSet::CLetterFader : public Ogre::Camera::Listener
{
    public:

    CLetterFader( Ogre::Camera* camera, Ogre::ManualObject* labels, Float32 letterHeight )
        : m_camera( camera ), m_labels( labels ), m_letterHeight( letterHeight )
    {
        m_camera->addListener( this );
    }

    virtual ~CLetterFader() GUCEF_VIRTUAL_OVERRIDE
    {
    }

    Ogre::Camera* GetCamera( void ) const { return m_camera; }

    /** Takes the listener off the camera, when the camera is still there */
    void Detach( bool cameraAlive )
    {
        if ( cameraAlive && GUCEF_NULL != m_camera )
            m_camera->removeListener( this );
        m_camera = GUCEF_NULL;
    }

    virtual void cameraPreRenderScene( Ogre::Camera* camera ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( GUCEF_NULL == m_camera || camera != m_camera )
            return;
        const Ogre::Viewport* viewport = camera->getViewport();
        const UInt32 viewHeight = GUCEF_NULL != viewport ? (UInt32) viewport->getActualHeight() : 0;
        Float32 pixels = 0.0f;
        if ( Ogre::PT_ORTHOGRAPHIC == camera->getProjectionType() )
            pixels = camera->getOrthoWindowHeight() > 0.0f ? m_letterHeight / camera->getOrthoWindowHeight() * (Float32) viewHeight : 0.0f;
        else
        {
            const Ogre::AxisAlignedBox& box = m_labels->getWorldBoundingBox( true );
            const Float32 distance = box.isNull() ? 0.0f : ( box.getCenter() - camera->getDerivedPosition() ).length();
            pixels = CShowcaseView::GetLabelPixelHeight( m_letterHeight, distance, Ogre::Degree( camera->getFOVy() ).valueDegrees(), viewHeight );
        }
        const bool readable = CShowcaseView::IsLabelReadable( pixels );
        if ( readable != m_labels->getVisible() )
            m_labels->setVisible( readable );
    }

    private:

    Ogre::Camera* m_camera;
    Ogre::ManualObject* m_labels;
    Float32 m_letterHeight;
};

/*-------------------------------------------------------------------------*/

COgreStageLineSet::COgreStageLineSet( CIWorkbenchStage& stage, Ogre::ManualObject* object )
    : CIStageLineSet()
    , m_stage( stage )
    , m_object( object )
    , m_fader( GUCEF_NULL )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

}

/*-------------------------------------------------------------------------*/

COgreStageLineSet::~COgreStageLineSet()
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    RemoveFader();
}

/*-------------------------------------------------------------------------*/

void
COgreStageLineSet::RemoveFader( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_fader )
        return;
    COgreWorkbenchStage* stage = dynamic_cast< COgreWorkbenchStage* >( &m_stage );
    m_fader->Detach( GUCEF_NULL != Ogre::Root::getSingletonPtr() && GUCEF_NULL != stage && stage->IsInitialized() && stage->GetCamera() == m_fader->GetCamera() );
    GUCEF_DELETE m_fader;
    m_fader = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreStageLineSet::SetLetterFade( Float32 letterHeight )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    RemoveFader();
    if ( letterHeight <= 0.0f || GUCEF_NULL == m_object )
        return;
    COgreWorkbenchStage* stage = dynamic_cast< COgreWorkbenchStage* >( &m_stage );
    if ( GUCEF_NULL != stage && GUCEF_NULL != stage->GetCamera() )
        m_fader = GUCEF_NEW CLetterFader( stage->GetCamera(), m_object, letterHeight );
}

/*-------------------------------------------------------------------------*/

void
COgreStageLineSet::SetLines( const TStageLineVertexVector& lines )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( GUCEF_NULL == m_object )
        return;
    COgreWorkbenchStage::FillLineObject( *m_object, lines );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
COgreStageLineSet::Clear( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( GUCEF_NULL == m_object )
        return;
    m_object->clear();
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
COgreStageLineSet::SetVisible( bool visible )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( GUCEF_NULL == m_object )
        return;
    m_object->setVisible( visible );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
COgreStageLineSet::SetVisibilityKind( EStageVisibilityKind kind )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( GUCEF_NULL == m_object )
        return;
    m_object->setVisibilityFlags( (Ogre::uint32) kind );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
COgreStageLineSet::Attach( Ogre::ManualObject* object )
{GUCEF_TRACE;

    if ( object != m_object )
        RemoveFader();
    m_object = object;
}

/*-------------------------------------------------------------------------*/

void
COgreStageLineSet::Detach( void )
{GUCEF_TRACE;

    RemoveFader();
    m_object = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Ogre::ManualObject*
COgreStageLineSet::GetManualObject( void ) const
{GUCEF_TRACE;

    return m_object;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
