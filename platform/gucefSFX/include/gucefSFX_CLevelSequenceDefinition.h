/*
 *  gucefSFX: The cooked form of a level sequence (.gupseq)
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

#ifndef GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H
#define GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H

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

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_SFX_MACROS_H
#include "gucefSFX_macros.h"
#define GUCEF_SFX_MACROS_H
#endif /* GUCEF_SFX_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The cooked form of a level sequence, written by the cooker as "<scene stem>.<sequence>.gupseq.<codec>" (the codec is the last
 *  extension: Load() and Save() choose the data store codec from it, so a text and a binary data node file both work). It names the
 *  nodes, cameras and animation states by the names the cooked scene gives them, so that CLevelSequencePlayer finds them in a loaded
 *  scene. Times are seconds, distances metres, angles radians. This class holds data; the playing is CLevelSequencePlayer.

 */
class GUCEF_SFX_PUBLIC_CPP CLevelSequenceDefinition : public CORE::CIDataNodeSerializable
{
    public:

    static const char* const FormatName;        /**< "gupseq" */
    static const UInt32 FormatVersion = 1;
    static const char* const FileExtension;     /**< "gupseq": the first of the two extensions, the codec is the second */

    // the parameters of a material track that every material without a graph can have, by their names in glTF; colours are linear
    static const char* const BaseColourFactor;  /**< "baseColorFactor": r, g, b and the opacity of a surface that blends */
    static const char* const EmissiveFactor;    /**< "emissiveFactor": r, g, b of the emission, with its strength in it */
    static const char* const MetallicFactor;    /**< "metallicFactor": component 0 */
    static const char* const RoughnessFactor;   /**< "roughnessFactor": component 0 */

    class GUCEF_SFX_PUBLIC_CPP SKey
    {
        public:

        Float32 time;
        Float32 value;
        Float32 inTangent;
        Float32 outTangent;
        UInt8 interpolation;                    /**< 0 step, 1 linear, 2 cubic */

        SKey( void );
    };
    typedef GUCEF::vector< SKey > TKeyVector;

    class GUCEF_SFX_PUBLIC_CPP SPropertyTrack
    {
        public:

        CORE::CString node;                     /**< the name of the node in the cooked scene */
        CORE::CString property;                 /**< see CAssetSequence */
        TKeyVector keys;

        SPropertyTrack( void );
    };

    /** One number of a parameter of a material, or of a parameter collection that materials read */
    class GUCEF_SFX_PUBLIC_CPP SMaterialTrack
    {
        public:

        CORE::CString material;                 /**< the resource name of the cooked material, empty for a collection */
        CORE::CString collection;               /**< the name of the collection, empty for a material */
        CORE::CString parameter;                /**< a parameter of the graph of the material or of the collection, or one of the factors above */
        UInt32 component;                       /**< 0 to 3: x, y, z, w or r, g, b, a */
        TKeyVector keys;

        SMaterialTrack( void );
    };

    class GUCEF_SFX_PUBLIC_CPP SCameraCut
    {
        public:

        Float32 time;
        CORE::CString camera;                   /**< the name of the node that holds the camera, empty: no camera */

        SCameraCut( void );
    };

    class GUCEF_SFX_PUBLIC_CPP SEvent
    {
        public:

        Float32 time;
        Float32 endTime;                        /**< a repeater fires on each frame until endTime, else equal to time */
        CORE::CString name;
        CORE::CString node;
        bool forwards;
        bool backwards;
        CORE::CDataNode payload;

        SEvent( void );
    };

    class GUCEF_SFX_PUBLIC_CPP SAudio
    {
        public:

        Float32 start;
        Float32 end;
        Float32 offset;
        CORE::CString node;                     /**< empty: not positional */
        CORE::CString effect;                   /**< the cooked audio effect resource */
        TKeyVector volume;
        TKeyVector pitch;

        SAudio( void );
    };

    class GUCEF_SFX_PUBLIC_CPP SClip
    {
        public:

        Float32 start;
        Float32 end;
        Float32 offset;
        Float32 playRate;
        bool reverse;
        CORE::CString node;
        CORE::CString clip;

        SClip( void );
    };

    class GUCEF_SFX_PUBLIC_CPP SSubSequence
    {
        public:

        Float32 start;
        Float32 end;
        Float32 offset;
        Float32 timeScale;
        CORE::CString file;                     /**< the resource name of the .gupseq of the sub sequence */

        SSubSequence( void );
    };

    CORE::CString m_name;
    Float32 m_start;
    Float32 m_end;
    Float32 m_frameRate;
    bool m_autoPlay;
    Int32 m_loopCount;                            /**< -1: forever */
    Float32 m_playRate;
    Float32 m_startTime;
    bool m_randomStartTime;
    bool m_restoreState;
    bool m_disableCameraCuts;
    bool m_pauseAtEnd;
    CORE::CString::StringVector m_animations;     /**< the names of the animation states of the transform channels */
    GUCEF::vector< SCameraCut > m_cameraCuts;
    GUCEF::vector< SPropertyTrack > m_properties;
    GUCEF::vector< SMaterialTrack > m_materials;
    GUCEF::vector< SEvent > m_events;
    GUCEF::vector< SAudio > m_audio;
    GUCEF::vector< SClip > m_clips;
    GUCEF::vector< SSubSequence > m_subSequences;

    CLevelSequenceDefinition( void );

    /** Whether the definition holds no tracks, cuts, events, audio, clips, sub sequences or animations */
    bool IsEmpty( void ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Reads a ".gupseq.<codec>" file at a VFS path with the data store codec of its last extension; 'problem' says why not */
    static bool Load( const CORE::CString& vfsPath, CLevelSequenceDefinition& out, CORE::CString& problem );

    /** Writes the definition to a VFS path with the data store codec of its last extension */
    static bool Save( const CORE::CString& vfsPath, const CLevelSequenceDefinition& definition, CORE::CString& problem );
};

/*-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H ? */
