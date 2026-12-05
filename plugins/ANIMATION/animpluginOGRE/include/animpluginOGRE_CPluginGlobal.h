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

#ifndef GUCEF_ANIMPLUGIN_OGRE_CPLUGINGLOBAL_H
#define GUCEF_ANIMPLUGIN_OGRE_CPLUGINGLOBAL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONCODEC_H
#include "animpluginOGRE_COgreSkeletonCodec.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONCODEC_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONCODEC_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The global of the plugin: registers what the plugin adds to gucefANIMATION (the codec "ogre-skeleton") when the
 *  plugin loads and removes it again when it unloads. Made by the plugin entry points, which the plugin control calls
 *  one at a time; an application that links the plugin directly calls Load() and Deinstance() itself.
 */
class GUCEF_ANIMPLUGIN_OGRE_EXPORT_CPP CPluginGlobal
{
    public:

    /** The global, made on first use */
    static CPluginGlobal* Instance( void );

    /** Unloads and destroys the global */
    static void Deinstance( void );

    /** Registers the codec with the codec registry of gucefANIMATION; false when that is not possible */
    bool Load( void );

    /** Removes the registrations */
    void Unload( void );

    bool IsLoaded( void ) const;

    private:

    CPluginGlobal( void );

    ~CPluginGlobal();

    CPluginGlobal( const CPluginGlobal& src );              /**< not implemented */
    CPluginGlobal& operator=( const CPluginGlobal& src );   /**< not implemented */

    private:

    CORE::CTFactory< ANIMATION::CIAnimationCodec, COgreSkeletonCodec, MT::CMutex > m_skeletonCodecFactory;
    bool m_loaded;

    static CPluginGlobal* g_instance;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRE_CPLUGINGLOBAL_H ? */
