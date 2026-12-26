/*
 *  AssetConverterLib: an animation graph of an asset, in the form gucefANIMATION reads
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

#ifndef ASSETCONVERTERLIB_CASSETANIMATIONGRAPH_H
#define ASSETCONVERTERLIB_CASSETANIMATIONGRAPH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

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
 *  An animation graph of an asset in the form gucefANIMATION reads (.animgraph.json, see
 *  ANIMATION::CAnimationGraphDefinition), with one difference: a clip is named by a token ClipToken( i ) into 'clips'
 *  (the asset whose conversion writes the clip, and the name of its animation), because the clip paths are only known
 *  to the graph exporter. A rig program (a "program" setting of a rigProgram node) is named the same way by a token
 *  ProgramToken( i ) into 'programs' (the asset whose conversion writes the rig document, and the name of the document).
 *  'nodes' are the node objects of the form ("id", "kind" and the settings of the kind).
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetAnimationGraph
{
    public:

    static const char* const ClipTokenPrefix;           /**< "@clip:" */
    static const char* const ProgramTokenPrefix;        /**< "@program:" */

    class ASSETCONVERTERLIB_PUBLIC_CPP SParameter
    {
        public:

        CORE::CString name;
        CORE::CString type;                             /**< "float", "int", "bool", "trigger", "vector2", "vector3" */
        Float32 defaultValue[ 3 ];
        bool hasRange;
        Float32 minimum;
        Float32 maximum;
        CORE::CString origin;                           /**< what it stands for in the source, e.g. "variable Speed" */

        SParameter( void );
    };

    class ASSETCONVERTERLIB_PUBLIC_CPP SClipReference
    {
        public:

        CORE::CString assetPath;                        /**< VFS path of the asset whose conversion writes the clip; empty: this asset */
        CORE::CString animationName;                    /**< the CAssetAnimation::name of that conversion */

        SClipReference( void );
    };

    class ASSETCONVERTERLIB_PUBLIC_CPP SProgramReference
    {
        public:

        CORE::CString assetPath;                        /**< VFS path of the asset whose conversion writes the rig program; empty: this asset */
        CORE::CString programName;                      /**< the CAssetRigDocument::name of the program */

        SProgramReference( void );
    };

    typedef GUCEF::vector< SParameter > TParameterVector;
    typedef GUCEF::vector< SClipReference > TClipReferenceVector;
    typedef GUCEF::vector< SProgramReference > TProgramReferenceVector;
    typedef GUCEF::vector< CORE::CDataNode > TNodeVector;
    typedef GUCEF::vector< CAssetAnimationGraph > TAnimationGraphVector;

    CORE::CString name;
    CORE::CString profile;                              /**< rig profile of role space clips ("humanoid"), empty for skeleton space */
    CORE::CString root;                                 /**< id of the root node */
    TParameterVector parameters;
    TNodeVector nodes;
    TClipReferenceVector clips;
    TProgramReferenceVector programs;
    CORE::CString::StringVector drivenByGameLogic;      /**< parameters the source computes in logic that is not converted */
    CORE::CString units;                                /**< "source:unreal", "source:unity" */
    CORE::CString exportedPath;                         /**< set by the graph exporter */

    CAssetAnimationGraph( void );

    /** Index of the parameter of that name; -1 when there is none */
    Int32 FindParameter( const CORE::CString& parameterName ) const;

    /** Adds or finds by name; -1 when a parameter of that name has another type */
    Int32 AddParameter( const SParameter& parameter );

    /** Adds or finds (same asset path and animation name) a clip reference; returns its index */
    UInt32 AddClip( const CORE::CString& assetPath, const CORE::CString& animationName );

    static CORE::CString ClipToken( UInt32 clipIndex );
    static bool ParseClipToken( const CORE::CString& value, UInt32& clipIndex );

    /** Adds or finds (same asset path and program name) a rig program reference; returns its index */
    UInt32 AddProgram( const CORE::CString& assetPath, const CORE::CString& programName );

    static CORE::CString ProgramToken( UInt32 programIndex );
    static bool ParseProgramToken( const CORE::CString& value, UInt32& programIndex );

    /** A new node object with "id" and "kind" set; NULL when the id is taken or empty. The pointer is valid until the next AddNode */
    CORE::CDataNode* AddNode( const CORE::CString& id, const CORE::CString& kind );
    CORE::CDataNode* FindNode( const CORE::CString& id );
    const CORE::CDataNode* FindNode( const CORE::CString& id ) const;

    /** An id not used yet: 'wanted', else 'wanted#2', 'wanted#3', ... */
    CORE::CString MakeUniqueNodeId( const CORE::CString& wanted ) const;

    /**
     *  The document of the .animgraph.json: "format" "animgraph", "version" 1, "profile" when set, "parameters" (name,
     *  type, default (array for vectors), min/max when hasRange), "root", "nodes" with every string value that is a clip
     *  token, at any depth, replaced by clipPaths[ index ]. False with the reason for a token out of range.
     */
    bool BuildDocument( const CORE::CString::StringVector& clipPaths, CORE::CDataNode& document, CORE::CString& problem ) const;

    /** As above, and every string value that is a program token replaced by programPaths[ index ] */
    bool BuildDocument( const CORE::CString::StringVector& clipPaths, const CORE::CString::StringVector& programPaths, CORE::CDataNode& document, CORE::CString& problem ) const;

    /** Facts for the sidecar: name, profile, root, file (exportedPath), units, parameters, clips [ { asset, animation } ], programs [ { asset, program } ], drivenByGameLogic, nodeCount */
    void Serialize( CORE::CDataNode& node ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETANIMATIONGRAPH_H ? */
