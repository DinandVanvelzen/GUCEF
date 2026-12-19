/*
 *  pluginglueOGRE: The sub render state of the per instance record of a mesh particle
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

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEBLOOM_H
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEBLOOM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#include "OgrePrerequisites.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENELOOKBLOOM_H
#include "pluginglueOGRE_CSceneLookBloom.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENELOOKBLOOM_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENELOOKBLOOM_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CLOOKSETTINGS_H
#include "pluginglueOGRE_CLookSettings.h"
#define GUCEF_PLUGINGLUE_OGRE_CLOOKSETTINGS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLOOKSETTINGS_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_MACROS_H
#include "AssetWorkbenchStageOGRE_macros.h"
#define ASSETWORKBENCHSTAGEOGRE_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The bloom of the viewports of the stage and of the capture of the stage: the compositor GucefSceneLook/Bloom of pluginglueOGRE
 *  in the chain of a viewport, with the settings of this object and an exposure (the scene of the stage is not exposed by a look).
 *  The scene is drawn into a float target, the bright part of it spreads, and the sum goes to the 8 bit target of the viewport, so
 *  the colours above 1 of GucefHdrColour particles light their surroundings. Off by default: the census of the effects compares
 *  stages without it.
 *
 *  The defaults of the process (--bloom, --exposure of the workbench) are what a new object starts with. The viewports and their
 *  chains are owned by the render target: Release() only forgets them.
 */
class ASSETWORKBENCHSTAGEOGRE_PUBLIC_CPP COgreStageBloom
{
    public:

    /** Whether new objects start enabled (--bloom on) */
    static void SetDefaultEnabled( bool enabled );
    static bool IsDefaultEnabled( void );

    /** The exposure of new objects in stops: the scene is multiplied by 2 to the power of it (--exposure) */
    static void SetDefaultExposureEv( Float32 ev );
    static Float32 GetDefaultExposureEv( void );

    COgreStageBloom( void );
    ~COgreStageBloom();

    void SetEnabled( bool enabled );
    bool IsEnabled( void ) const;

    void SetExposureEv( Float32 ev );
    Float32 GetExposureEv( void ) const;

    /** The bloom settings: intensity, threshold, scatter, tint (UE defaults: 0.675 intensity, threshold 1 so that only colours above white bloom) */
    void SetSettings( const GUCEF::PLUGINGLUE::OGRE::CLookSettings& settings );
    const GUCEF::PLUGINGLUE::OGRE::CLookSettings& GetSettings( void ) const;

    /**
     *  Puts the bloom compositor in the chain of the viewport when the object is enabled and the render system supports it (a float
     *  target and the compositor of pluginglueOGRE). True when the viewport has the bloom afterwards; false (and a log line, once)
     *  when it is enabled but cannot be had.
     */
    bool Attach( Ogre::Viewport* viewport );

    /** Forgets the viewports that were attached: the render target removes them with their chains */
    void Release( void );

    /** The number of viewports with the bloom */
    size_t GetAttachedCount( void ) const;

    private:

    typedef GUCEF::vector< GUCEF::PLUGINGLUE::OGRE::CSceneLookBloom* > TListenerVector;

    COgreStageBloom( const COgreStageBloom& src );
    COgreStageBloom& operator=( const COgreStageBloom& src );

    bool m_isEnabled;
    bool m_isWarned;
    Float32 m_exposureEv;
    GUCEF::PLUGINGLUE::OGRE::CLookSettings m_settings;
    TListenerVector m_listeners;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEBLOOM_H ? */
