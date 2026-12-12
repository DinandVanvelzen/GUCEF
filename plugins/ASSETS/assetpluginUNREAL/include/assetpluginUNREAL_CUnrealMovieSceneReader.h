/*
 *  assetpluginUNREAL: Reads the movie scene of a LevelSequence export of an editor package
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENEREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENEREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENE_H
#include "assetpluginUNREAL_CUnrealMovieScene.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENE_H ? */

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
 *  Reads a LevelSequence export: its MovieScene export with the bindings, tracks and sections, the binding references, and the channels
 *  of both generations (MovieSceneFloatChannel, MovieSceneDoubleChannel and the RichCurve form of old packages) into a CUnrealMovieScene.
 *
 *  The movie scene is the one that the MovieScene property of the LevelSequence names. Bindings come from the Spawnables and Possessables
 *  lists, the tracks of a binding from the ObjectBindings list; tracks of the lists MasterTracks (UE4 to UE5.1) and Tracks (UE5.2 and
 *  later) belong to no binding, except for the camera cut track (the CameraCutTrack property or a master track of that class), which
 *  becomes the camera cuts. The channels of a section are keyed "Translation.0" to "Translation.2", "Rotation.0" to "Rotation.2" (roll,
 *  pitch, yaw), "Scale.0" to "Scale.2", or the property name of the track for a float or double section. The RichCurve form of old
 *  packages (keys in seconds) is converted to a channel in ticks of the tick resolution of the movie scene.
 *
 *  Sections that are not active (bIsActive false) are left out and noted.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealMovieSceneReader
{
    public:

    CUnrealMovieSceneReader( void );

    bool Read( CUnrealPackage& package, UInt32 levelSequenceExport, CUnrealMovieScene& out );

    const CORE::CString& GetError( void ) const;

    const CORE::CString::StringVector& GetNotes( void ) const;

    private:

    CUnrealMovieSceneReader( const CUnrealMovieSceneReader& src );            /**< not implemented */
    CUnrealMovieSceneReader& operator=( const CUnrealMovieSceneReader& src ); /**< not implemented */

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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENEREADER_H ? */
