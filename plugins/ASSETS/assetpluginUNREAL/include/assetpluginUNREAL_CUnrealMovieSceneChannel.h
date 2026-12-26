/*
 *  assetpluginUNREAL: A channel of a movie scene (MovieSceneFloatChannel, MovieSceneDoubleChannel): keys over time and their evaluation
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENECHANNEL_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENECHANNEL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#include "assetpluginUNREAL_macros.h"
#define GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_MACROS_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALARCHIVEREADER_H
#include "assetpluginUNREAL_CUnrealArchiveReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALARCHIVEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALARCHIVEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALVERSIONCONTEXT_H
#include "assetpluginUNREAL_CUnrealVersionContext.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALVERSIONCONTEXT_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALVERSIONCONTEXT_H ? */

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
 *  A curve of the sequencer: the key times (frame numbers in ticks of the tick resolution), the key values with their tangents and
 *  interpolation modes, the default value and the extrapolation before the first and after the last key. The editor packages of the
 *  engine releases from the one that serialises the channel completely (FSequencerObjectVersion::SerializeFloatChannelCompletely or
 *  FFortniteMainBranchObjectVersion::SerializeFloatChannelShowCurve) store a channel as a binary struct, read by Read() into a
 *  node: attributes count, defaultValue, hasDefault, tickNumerator, tickDenominator, preExtrap, postExtrap, and the keys as one
 *  packed child "keys" in the layout documented at Read(). Older packages tag the properties of the channel; FromNode() accepts the node
 *  of that form too.
 *
 *  The packed child "keys" holds count records of PackedKeyBytes (31) bytes, little endian: Int32 frame, Float64 value, Float32 arrive
 *  tangent, leave tangent, arrive weight, leave weight, then UInt8 weight mode, interpolation mode, tangent mode. Key values of a
 *  float channel are widened to Float64.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealMovieSceneChannel
{
    public:

    /** One key value: the value, the tangent data and the modes */
    class SKey
    {
        public:

        Float64 value;
        Float32 arriveTangent;
        Float32 leaveTangent;
        Float32 arriveWeight;
        Float32 leaveWeight;
        UInt8 weightMode;           /**< ERichCurveTangentWeightMode: 0 none, 1 arrive, 2 leave, 3 both */
        UInt8 interpMode;           /**< ERichCurveInterpMode: 0 linear, 1 constant, 2 cubic, 3 none */
        UInt8 tangentMode;          /**< ERichCurveTangentMode: 0 auto, 1 user, 2 break, 3 none */

        SKey( void );
    };

    typedef GUCEF::vector< Int32 > TFrameVector;
    typedef GUCEF::vector< SKey > TValueVector;

    TFrameVector times;             /**< the frame number of every key, in ticks */
    TValueVector values;            /**< one value per time */
    Float64 defaultValue;
    bool hasDefaultValue;
    Int32 tickNumerator;            /**< the tick resolution in ticks per second: numerator / denominator */
    Int32 tickDenominator;
    UInt8 preExtrapolation;         /**< ERichCurveExtrapolation: 0 cycle, 1 cycle with offset, 2 oscillate, 3 linear, 4 constant, 5 none */
    UInt8 postExtrapolation;

    /** The size of one key in the packed child "keys" of the node that Read() makes */
    static const UInt32 PackedKeyBytes = 31;

    CUnrealMovieSceneChannel( void );

    /** Whether the struct of this name is a movie scene channel (MovieSceneFloatChannel, MovieSceneDoubleChannel) */
    static bool IsChannelStruct( const CORE::CString& structName );

    /**
     *  Whether the packages of these versions store the channel as a binary struct: the sequencer custom version is at least
     *  SerializeFloatChannelCompletely (12) or the Fortnite main branch custom version is at least SerializeFloatChannelShowCurve (53).
     */
    static bool IsNativeSerialized( const CUnrealVersionContext& versions );

    /**
     *  Reads the binary form of a channel. isDouble tells MovieSceneDoubleChannel (32 byte key values) from
     *  MovieSceneFloatChannel (28 byte key values). On false the reader is in the error state.
     */
    static bool Read( CUnrealArchiveReader& reader, const CUnrealVersionContext& versions, bool isDouble, Int64 declaredSize, CORE::CDataNode& node );

    /** Takes a channel from the node that Read() makes, or from the tagged properties of an older channel */
    static bool FromNode( const CORE::CDataNode& node, CUnrealMovieSceneChannel& out );

    /** The value of the channel at the tick */
    Float64 Evaluate( Int64 tick ) const;

    /** Ticks to seconds with the tick resolution of the channel */
    Float64 TickToSeconds( Int64 tick ) const;

    /** Whether a cubic key has weighted tangents: Evaluate() uses the unweighted form for these, an approximation */
    bool HasWeightedTangents( void ) const;

    private:

    Float64 EvaluateInside( Float64 tick ) const;
    Float64 EvaluateOutside( Int64 tick, bool before ) const;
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMOVIESCENECHANNEL_H ? */
