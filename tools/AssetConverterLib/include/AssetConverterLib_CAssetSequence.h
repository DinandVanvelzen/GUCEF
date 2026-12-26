/*
 *  AssetConverterLib: A sequence of a scene: property tracks, camera cuts, events, audio, clips and sub sequences over time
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

#ifndef ASSETCONVERTERLIB_CASSETSEQUENCE_H
#define ASSETCONVERTERLIB_CASSETSEQUENCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A level sequence: a timeline whose transform channels live in the animation of the scene it names ('animation') and whose other
 *  tracks are kept here, keyed to nodes of the scene by index. Times are seconds. The tracks are data: the sequence plays through the
 *  runtime that loads the cooked form (".gupseq").
 *
 *  Property tracks name a property of a node: "horizontalFov" (radians), "focalLength", "aperture", "focusDistance" (scene units),
 *  "lightIntensity", "lightColour.r|g|b", "visible" and "spawned" (step, 0 or 1), "fade", "fadeColour.r|g|b", or
 *  "<component>.<source property>" for a property that is kept as data.
 *
 *  Material tracks move a component of a parameter of a material graph: of a material of the scene, or of a parameter collection for all
 *  materials that read it. The parameters of a material without a graph are its glTF factors: "baseColorFactor" (r, g, b and the opacity),
 *  "emissiveFactor" (r, g, b, which the emissive strength of the material multiplies), "metallicFactor" and "roughnessFactor".
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetSequence
{
    public:

    enum EInterpolation
    {
        INTERPOLATION_STEP = 0,
        INTERPOLATION_LINEAR  ,
        INTERPOLATION_CUBIC
    };

    class ASSETCONVERTERLIB_PUBLIC_CPP SKey
    {
        public:

        Float32 time;
        Float32 value;
        Float32 inTangent;
        Float32 outTangent;
        UInt8 interpolation;            /**< an EInterpolation */

        SKey( void );
    };
    typedef GUCEF::vector< SKey > TKeyVector;

    class ASSETCONVERTERLIB_PUBLIC_CPP SPropertyTrack
    {
        public:

        Int32 node;                     /**< index in CAssetScene::nodes */
        CORE::CString property;
        TKeyVector keys;

        SPropertyTrack( void );
    };

    class ASSETCONVERTERLIB_PUBLIC_CPP SMaterialTrack
    {
        public:

        Int32 material;                 /**< index in CAssetScene::materials, -1 for a collection */
        CORE::CString collection;       /**< the name of the parameter collection, empty for a material */
        CORE::CString parameter;
        UInt32 component;               /**< 0 to 3: x, y, z, w or r, g, b, a */
        TKeyVector keys;

        SMaterialTrack( void );
    };

    class ASSETCONVERTERLIB_PUBLIC_CPP SCameraCut
    {
        public:

        Float32 time;
        Int32 cameraNode;               /**< the node that holds the camera, -1 when the cut names none */

        SCameraCut( void );
    };

    class ASSETCONVERTERLIB_PUBLIC_CPP SEvent
    {
        public:

        Float32 time;
        Float32 endTime;                /**< a repeater fires on each frame until endTime, else equal to time */
        CORE::CString name;
        CORE::CDataNode payload;
        Int32 node;
        bool forwards;                  /**< fires when the time runs forwards */
        bool backwards;                 /**< fires when the time runs backwards */

        SEvent( void );
    };

    class ASSETCONVERTERLIB_PUBLIC_CPP SAudio
    {
        public:

        Float32 start;
        Float32 end;
        Float32 offset;
        Int32 node;                     /**< the node the sound is played at, -1: not positional */
        Int32 audioEffect;              /**< index in CAssetScene::audioEffects, -1 */
        TKeyVector volume;
        TKeyVector pitch;

        SAudio( void );
    };

    class ASSETCONVERTERLIB_PUBLIC_CPP SClip
    {
        public:

        Float32 start;
        Float32 end;
        Float32 offset;
        Float32 playRate;
        bool reverse;
        Int32 node;
        CORE::CString clip;             /**< the name of an animation of the scene, or the source path of the animation asset */

        SClip( void );
    };

    class ASSETCONVERTERLIB_PUBLIC_CPP SSubSequence
    {
        public:

        Float32 start;
        Float32 end;
        Float32 offset;
        Float32 timeScale;
        Int32 sequence;                 /**< index in CAssetScene::sequences, -1 */
        CORE::CString source;           /**< the source path of the sequence */

        SSubSequence( void );
    };

    typedef GUCEF::vector< SPropertyTrack > TPropertyTrackVector;
    typedef GUCEF::vector< SMaterialTrack > TMaterialTrackVector;
    typedef GUCEF::vector< SCameraCut > TCameraCutVector;
    typedef GUCEF::vector< SEvent > TEventVector;
    typedef GUCEF::vector< SAudio > TAudioVector;
    typedef GUCEF::vector< SClip > TClipVector;
    typedef GUCEF::vector< SSubSequence > TSubSequenceVector;
    typedef GUCEF::vector< CAssetSequence > TSequenceVector;

    CORE::CString m_name;
    Int32 m_node;                         /**< the node of the sequence actor, -1 */
    Int32 m_animation;                    /**< index in CAssetScene::animations of the transform channels of the sequence, -1 */
    Float32 m_start;                      /**< seconds, the playback range */
    Float32 m_end;
    Float32 m_frameRate;
    bool m_autoPlay;
    Int32 m_loopCount;                    /**< -1: forever */
    Float32 m_playRate;
    Float32 m_startTime;
    bool m_randomStartTime;
    bool m_restoreState;
    bool m_disableCameraCuts;
    bool m_pauseAtEnd;
    TPropertyTrackVector m_properties;
    TMaterialTrackVector m_materials;
    TCameraCutVector m_cameraCuts;
    TEventVector m_events;
    TAudioVector m_audio;
    TClipVector m_clips;
    TSubSequenceVector m_subSequences;
    CORE::CDataNode m_extras;             /**< unconverted data: camera shakes, actor references, source paths */

    CAssetSequence( void );

    /**
     *  Renumbers the nodes the tracks name; an entry of -1 (or an index beyond the list) is a removed node: its property tracks,
     *  camera cuts, audio and clips go, an event keeps firing without its node, the node of the sequence actor becomes -1. A reference
     *  to no node (-1) stays.
     */
    void RemapNodes( const GUCEF::vector< Int32 >& oldToNew );

    /** Renumbers the materials the tracks name; the tracks of a material that is removed (an entry of -1, or an index beyond the list) go */
    void RemapMaterials( const GUCEF::vector< Int32 >& oldToNew );

    /** Whether a track moves a parameter of the material */
    bool HasTrackOfMaterial( UInt32 material ) const;

    /** Multiplies the values and tangents of the distance valued property tracks ("focusDistance") */
    void ScaleDistances( Float32 scale );

    bool Serialize( CORE::CDataNode& dataNode ) const;

    bool Deserialize( const CORE::CDataNode& dataNode );
};

/*-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETSEQUENCE_H ? */
