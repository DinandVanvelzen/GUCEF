/*
 *  assetpluginUNREAL: Reads the AnimationSequencerDataModel of an AnimSequence of UE 5.2 and later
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCERMODELREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCERMODELREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCE_H
#include "assetpluginUNREAL_CUnrealAnimSequence.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCE_H ? */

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
 *  Reads the animation of an export of the class AnimationSequencerDataModel: the control rig track of its movie scene, the
 *  channels of its transform controls sampled at the frame rate of the model into the tracks of a CUnrealAnimSequence.
 *
 *  The model refers to a movie scene whose control rig track holds sections with the transform controls (name Bone_CONTROL, nine
 *  channels each: translation, rotation as roll, pitch, yaw, scale) and scalar controls (the float curves). The frames from the start
 *  to the end of the playback range (without one: of the keys) are sampled at the frame rate of the model, both ends included. A
 *  control gives a track only for the groups (translation, rotation, scale) that have keys or a default value. Sections of another
 *  execute mode than Direct make Read() fail with an error that names the mode.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealAnimSequencerModelReader
{
    public:

    /** Fills the tracks, curves and timing of out; notes receives what was noticed on the way */
    static bool Read( CUnrealPackage& package, Int32 modelExport, CUnrealAnimSequence& out, CORE::CString& error, CORE::CString::StringVector& notes );

    private:
    CUnrealAnimSequencerModelReader( void );    /**< only static members */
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMSEQUENCERMODELREADER_H ? */
