/*
 *  guidriverOgreNext: gucefGUI window backend that gives OgreNext windows on the platform windows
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

#include <OgreTextureGpu.h>
#include <OgreRenderPassDescriptor.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "guidriverOgreNext_COgreNextGuiDrawContext.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVEROGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextGuiDrawContext::COgreNextGuiDrawContext( void )
    : m_renderSystem( GUCEF_NULL )
    , m_target( GUCEF_NULL )
    , m_renderPassDesc( GUCEF_NULL )
    , m_isCapture( false )
    , m_isOverlayAlone( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextGuiDrawContext::~COgreNextGuiDrawContext()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
COgreNextGuiDrawContext::Update( Ogre::RenderSystem* renderSystem                 ,
                                 Ogre::TextureGpu* target                         ,
                                 const Ogre::RenderPassDescriptor* renderPassDesc ,
                                 bool isCapture                                   ,
                                 bool isOverlayAlone                              )
{GUCEF_TRACE;

    m_renderSystem = renderSystem;
    m_target = target;
    m_renderPassDesc = renderPassDesc;
    m_isCapture = isCapture;
    m_isOverlayAlone = isOverlayAlone;
}

/*-------------------------------------------------------------------------*/

Ogre::RenderSystem*
COgreNextGuiDrawContext::GetRenderSystem( void ) const
{GUCEF_TRACE;

    return m_renderSystem;
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
COgreNextGuiDrawContext::GetTarget( void ) const
{GUCEF_TRACE;

    return m_target;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextGuiDrawContext::GetTargetWidth( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_target ? (UInt32) m_target->getWidth() : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextGuiDrawContext::GetTargetHeight( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_target ? (UInt32) m_target->getHeight() : 0;
}

/*-------------------------------------------------------------------------*/

const Ogre::RenderPassDescriptor*
COgreNextGuiDrawContext::GetRenderPassDescriptor( void ) const
{GUCEF_TRACE;

    return m_renderPassDesc;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGuiDrawContext::IsCapture( void ) const
{GUCEF_TRACE;

    return m_isCapture;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextGuiDrawContext::IsOverlayAlone( void ) const
{GUCEF_TRACE;

    return m_isOverlayAlone;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVEROGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
