/*
 *  animpluginOGRE: GUCEF plugin joining gucefANIMATION and Ogre 1.x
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#include "gucefANIMATION_CAnimationGlobal.h"
#define GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#endif /* GUCEF_ANIMATION_CANIMATIONGLOBAL_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCODECREGISTRY_H
#include "gucefANIMATION_CAnimationCodecRegistry.h"
#define GUCEF_ANIMATION_CANIMATIONCODECREGISTRY_H
#endif /* GUCEF_ANIMATION_CANIMATIONCODECREGISTRY_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONCODEC_H
#include "animpluginOGRE_COgreSkeletonCodec.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONCODEC_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONCODEC_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#include "animpluginOGRE_CPluginGlobal.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUCEF_ANIMPLUGINOGRE_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPluginGlobal* CPluginGlobal::g_instance = GUCEF_NULL;

/*-------------------------------------------------------------------------*/

CPluginGlobal*
CPluginGlobal::Instance( void )
{GUCEF_TRACE;

    // called by the plugin entry points, which the plugin control calls one at a time, or by an application that links the plugin
    if ( GUCEF_NULL == g_instance )
        g_instance = GUCEF_NEW CPluginGlobal();
    return g_instance;
}

/*-------------------------------------------------------------------------*/

void
CPluginGlobal::Deinstance( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == g_instance )
        return;
    GUCEF_DELETE g_instance;
    g_instance = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CPluginGlobal::CPluginGlobal( void )
    : m_skeletonCodecFactory( GUCEF_NULL )
    , m_loaded( false )
{GUCEF_TRACE;

    m_skeletonCodecFactory = GUCEF_NEW CORE::CTFactory< ANIMATION::CIAnimationCodec, COgreSkeletonCodec, MT::CMutex >();
}

/*-------------------------------------------------------------------------*/

CPluginGlobal::~CPluginGlobal()
{GUCEF_TRACE;

    Unload();
    GUCEF_DELETE m_skeletonCodecFactory;
    m_skeletonCodecFactory = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CPluginGlobal::Load( void )
{GUCEF_TRACE;

    if ( m_loaded )
        return true;
    ANIMATION::CAnimationGlobal* animation = ANIMATION::CAnimationGlobal::Instance();
    if ( GUCEF_NULL == animation )
        return false;

    CORE::CString::StringSet extensions;
    extensions.insert( CORE::CString( COgreSkeletonCodec::FileExtension ) );
    if ( !animation->GetCodecRegistry().RegisterCodec( CORE::CString( COgreSkeletonCodec::TypeName ), *m_skeletonCodecFactory, extensions ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, GUCEF_ANIMPLUGINOGRE_LINE_PLUGIN_NAME << ": the codec \"" << COgreSkeletonCodec::TypeName << "\" cannot be registered" );
        return false;
    }
    m_loaded = true;
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, GUCEF_ANIMPLUGINOGRE_LINE_PLUGIN_NAME << ": registered the codec \"" << COgreSkeletonCodec::TypeName << "\"" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPluginGlobal::Unload( void )
{GUCEF_TRACE;

    if ( !m_loaded )
        return;
    ANIMATION::CAnimationGlobal* animation = ANIMATION::CAnimationGlobal::Instance();
    if ( GUCEF_NULL != animation )
        animation->GetCodecRegistry().UnregisterCodec( CORE::CString( COgreSkeletonCodec::TypeName ) );
    m_loaded = false;
}

/*-------------------------------------------------------------------------*/

bool
CPluginGlobal::IsLoaded( void ) const
{GUCEF_TRACE;

    return m_loaded;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace GUCEF_ANIMPLUGINOGRE_LINE_NAMESPACE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
