/*
 *  pluginglueOGRE: the subsurface profiles of the subsurface profile shading model by resource name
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


#ifndef GUCEF_PLUGINGLUE_OGRE_CSUBSURFACEPROFILELIBRARY_H
#define GUCEF_PLUGINGLUE_OGRE_CSUBSURFACEPROFILELIBRARY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MATERIAL_CSUBSURFACEPROFILE_H
#include "gucefMATERIAL_CSubsurfaceProfile.h"
#define GUCEF_MATERIAL_CSUBSURFACEPROFILE_H
#endif /* GUCEF_MATERIAL_CSUBSURFACEPROFILE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Keeps the subsurface profiles (MATERIAL::CSubsurfaceProfile) by resource name ("<name>.gupsss.<codec>": the codec of
 *  the data store codec registry is the last extension of the name, never assumed). The lighting state
 *  GucefPbrLighting reads the specular lobes, the reflectance and the transmission of the profile of its surface from
 *  here; the subsurface scattering pass reads its kernel. A profile with a control the runtime does not have
 *  (CSubsurfaceProfile::GetUnsupportedControls) is refused by name. Owned by COgreGlobal; thread safe.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CSubsurfaceProfileLibrary
{
    public:

    CSubsurfaceProfileLibrary( void );

    ~CSubsurfaceProfileLibrary();

    /**
     *  Loads a profile from the Ogre resource groups (the empty group: every group) unless it is loaded; false with a
     *  reason in 'problem' when the resource is missing, no profile, not valid or has a control the runtime does not have
     */
    bool Load( const CORE::CString& resourceName, CORE::CString& problem, const CORE::CString& group = CORE::CString() );

    /** Adds a profile under a name; false with a reason when it is not valid or has a control the runtime does not have */
    bool Add( const CORE::CString& resourceName, const MATERIAL::CSubsurfaceProfile& profile, CORE::CString& problem );

    bool IsLoaded( const CORE::CString& resourceName ) const;

    /** The profile of a name; false when it is not loaded */
    bool GetProfile( const CORE::CString& resourceName, MATERIAL::CSubsurfaceProfile& profile ) const;

    void Clear( void );

    private:

    CSubsurfaceProfileLibrary( const CSubsurfaceProfileLibrary& src );              /**< not implemented */
    CSubsurfaceProfileLibrary& operator=( const CSubsurfaceProfileLibrary& src );   /**< not implemented */

    typedef GUCEF::map< CORE::CString, MATERIAL::CSubsurfaceProfile > TProfileMap;

    TProfileMap m_profiles;
    mutable MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CSUBSURFACEPROFILELIBRARY_H ? */
