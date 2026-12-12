/*
 *  assetpluginUNREAL: Reads a BodySetup or SkeletalBodySetup export of an editor package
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBODYSETUPREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBODYSETUPREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBODYSETUP_H
#include "assetpluginUNREAL_CUnrealBodySetup.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBODYSETUP_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBODYSETUP_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads the AggGeom of an export of the class BodySetup or SkeletalBodySetup (sphere, box, sphyl, tapered capsule and convex
 *  elements, both rotation forms of the engine releases) into a CUnrealBodySetup.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealBodySetupReader
{
    public:

    CUnrealBodySetupReader( void );

    bool Read( CUnrealPackage& package, UInt32 exportIndex, CUnrealBodySetup& out );

    const CORE::CString& GetError( void ) const;

    const CORE::CString::StringVector& GetNotes( void ) const;

    private:

    CUnrealBodySetupReader( const CUnrealBodySetupReader& src );            /**< not implemented */
    CUnrealBodySetupReader& operator=( const CUnrealBodySetupReader& src ); /**< not implemented */

    CORE::CString m_error;
    CORE::CString::StringVector m_notes;
};

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBODYSETUPREADER_H ? */
