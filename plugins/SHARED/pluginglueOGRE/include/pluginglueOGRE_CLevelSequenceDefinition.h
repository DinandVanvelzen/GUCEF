/*
 *  pluginglueOGRE: The cooked form of a level sequence (.gupseq)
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEDEFINITION_H
#define GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEDEFINITION_H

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
 *  The cooked form of a level sequence, written by the cooker as "<scene stem>.<sequence>.gupseq.<codec>" (the codec is the last
 *  extension: Load() and Save() choose the data store codec from it, so a text and a binary data node file both work). It names the
 *  nodes, cameras and animation states by the names the cooked scene gives them, so that CLevelSequencePlayer finds them in a loaded
 *  scene. Times are seconds, distances metres, angles radians. This class holds data; the playing is CLevelSequencePlayer.
 *
 *  STUB: Serialize(), Deserialize(), Load() and Save() are filled in by the sub work package WS22k1; the members and their defaults
 *  are complete.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CLevelSequenceDefinition : public CORE::CIDataNodeSerializable
{
    public:

    static const char* const FormatName;        /**< "gupseq" */
    static const UInt32 FormatVersion = 1;
    static const char* const FileExtension;     /**< "gupseq": the first of the two extensions, the codec is the second */

    struct GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP SKey
    {
        Float32 time;
        Float32 value;
        Float32 inTangent;
        Float32 outTangent;
        UInt8 interpolation;                    /**< 0 step, 1 linear, 2 cubic */

        SKey( void );
    };
    typedef GUCEF::vector< SKey > TKeyVector;

    struct GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP SPropertyTrack
    {
        CORE::CString node;                     /**< the name of the node in the cooked scene */
        CORE::CString property;                 /**< see CAssetSequence */
        TKeyVector keys;

        SPropertyTrack( void );
    };

    struct GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP SCameraCut
    {
        Float32 time;
        CORE::CString camera;                   /**< the name of the node that holds the camera, empty: no camera */

        SCameraCut( void );
    };

    struct GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP SEvent
    {
        Float32 time;
        Float32 endTime;                        /**< a repeater fires on each frame until endTime, else equal to time */
        CORE::CString name;
        CORE::CString node;
        bool forwards;
        bool backwards;
        CORE::CDataNode payload;

        SEvent( void );
    };

    struct GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP SAudio
    {
        Float32 start;
        Float32 end;
        Float32 offset;
        CORE::CString node;                     /**< empty: not positional */
        CORE::CString effect;                   /**< the cooked audio effect resource */
        TKeyVector volume;
        TKeyVector pitch;

        SAudio( void );
    };

    struct GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP SClip
    {
        Float32 start;
        Float32 end;
        Float32 offset;
        Float32 playRate;
        bool reverse;
        CORE::CString node;
        CORE::CString clip;

        SClip( void );
    };

    struct GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP SSubSequence
    {
        Float32 start;
        Float32 end;
        Float32 offset;
        Float32 timeScale;
        CORE::CString file;                     /**< the resource name of the .gupseq of the sub sequence */

        SSubSequence( void );
    };

    CORE::CString name;
    Float32 start;
    Float32 end;
    Float32 frameRate;
    bool autoPlay;
    Int32 loopCount;                            /**< -1: forever */
    Float32 playRate;
    Float32 startTime;
    bool randomStartTime;
    bool restoreState;
    bool disableCameraCuts;
    bool pauseAtEnd;
    CORE::CString::StringVector animations;     /**< the names of the animation states of the transform channels */
    GUCEF::vector< SCameraCut > cameraCuts;
    GUCEF::vector< SPropertyTrack > properties;
    GUCEF::vector< SEvent > events;
    GUCEF::vector< SAudio > audio;
    GUCEF::vector< SClip > clips;
    GUCEF::vector< SSubSequence > subSequences;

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

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEDEFINITION_H ? */
