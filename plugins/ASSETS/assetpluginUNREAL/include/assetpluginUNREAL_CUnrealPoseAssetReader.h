/*
 *  assetpluginUNREAL: Reads a PoseAsset export of an editor package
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPOSEASSETREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPOSEASSETREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPOSEASSET_H
#include "assetpluginUNREAL_CUnrealPoseAsset.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPOSEASSET_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPOSEASSET_H ? */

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
 *  Reads a PoseAsset export: the pose and curve names, the tracks, the pose data (the full source poses, else the local space poses through the influence indices) and the additive settings.
 *
 *  STUB: filled in by the sub work package WS10h. Until then Read() fails with the error "not implemented".
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealPoseAssetReader
{
    public:

    CUnrealPoseAssetReader( void );

    bool Read( CUnrealPackage& package, UInt32 poseAssetExport, CUnrealPoseAsset& out );

    const CORE::CString& GetError( void ) const;

    const CORE::CString::StringVector& GetNotes( void ) const;

    private:

    CUnrealPoseAssetReader( const CUnrealPoseAssetReader& src );            /**< not implemented */
    CUnrealPoseAssetReader& operator=( const CUnrealPoseAssetReader& src ); /**< not implemented */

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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPOSEASSETREADER_H ? */
