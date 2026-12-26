/*
 *  AssetConverterLib: library with the asset conversion pipeline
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

#ifndef ASSETCONVERTERLIB_CASSETDATAOBJECT_H
#define ASSETCONVERTERLIB_CASSETDATAOBJECT_H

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

#ifndef ASSETCONVERTERLIB_CASSETREFERENCE_H
#include "AssetConverterLib_CAssetReference.h"
#define ASSETCONVERTERLIB_CASSETREFERENCE_H
#endif /* ASSETCONVERTERLIB_CASSETREFERENCE_H ? */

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
 *  Data that a game reads: an enumeration, a structure type, a data asset, a table, the controls of a pawn, a behaviour
 *  tree, a physics material, a UI layout, a font description. The payload is the document of the kind, written by the
 *  importer of the source in the GUCEF data form and read by the runtime that uses the kind.
 *
 *  The GUCEF data form of a payload, one rule for every source: a property is a node with the attributes "name" (the
 *  friendly name) and "type" (bool, int, int64, float, double, string, name, text, enum, struct, array, set, map, ref,
 *  softRef, vector2, vector3, vector4, rotator, quat, colour, transform, guid) and the member "value"; an enumeration
 *  value names its data object ("enum"), the entry ("value") and the display text ("display"); a reference to another
 *  file is a node with the attributes "kind" (the id of an asset kind, CAssetKindRegistry::GetKindId()) and "path" (the
 *  path in the pack), and "object" when it names one data object of the file; the cooker adds "cooked", the resource
 *  name of the cooked file. Lengths and angles of the source keep the units of the source unless the kind says otherwise.
 *
 *  The normalisation leaves payloads alone. A scene that holds only data objects (no node, no mesh) is a valid import
 *  result.
 *
 *  The sidecar holds the objects ("dataObjects", Serialize()); the cooker writes one file per object, named
 *  "<name>.gupassetdata.<codec>", whose document is made by BuildDocument() unless the cook step of the kind writes its own file.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetDataObject
{
    public:

    typedef GUCEF::vector< CAssetDataObject > TDataObjectVector;

    /** The kinds of the vocabulary; any other text is a kind that a plugin and a cook step define */
    static const CORE::CString KindEnum;                /**< "enum": a user defined enumeration */
    static const CORE::CString KindStruct;              /**< "struct": a user defined structure type */
    static const CORE::CString KindObject;              /**< "object": the properties of an instance of a class */
    static const CORE::CString KindTable;               /**< "table": rows of one structure type */
    static const CORE::CString KindInputActions;        /**< "inputActions": actions and mapping contexts */
    static const CORE::CString KindBehaviorTree;        /**< "behaviorTree" */
    static const CORE::CString KindBehaviorTreeView;    /**< "behaviorTreeView": the places and comments of a behaviour tree in a diagram, named like the tree; not cooked */
    static const CORE::CString KindBehaviorTypes;       /**< "behaviorTypes": the descriptions of the node types that behaviour trees use; not cooked */
    static const CORE::CString KindBlackboard;          /**< "blackboard" */
    static const CORE::CString KindEnvQuery;            /**< "envQuery" */
    static const CORE::CString KindPhysicalMaterial;    /**< "physicalMaterial" */
    static const CORE::CString KindSoundConcurrency;    /**< "soundConcurrency" */
    static const CORE::CString KindUiLayout;            /**< "uiLayout" */
    static const CORE::CString KindFont;                /**< "font" */
    static const CORE::CString KindGraphReport;         /**< "graphReport": the facts of a graph that is not converted */

    /** The generic container of the cooked file: "gupassetdata" */
    static const CORE::CString FormatId;
    static const UInt32 FormatVersion;                  /**< 1 */

    /** The first extension of the generic container files: "<name>.gupassetdata.<codec>" */
    static const CORE::CString FileExtension;

    CORE::CString m_name;                         /**< the name of the object; unique per kind within a scene */
    CORE::CString m_kind;                         /**< "enum", "struct", ... (the constants above); selects the cook step */
    CORE::CString m_className;                    /**< the class of the source: "UserDefinedEnum", "BP_Behavior_C", ... */
    CORE::CString m_classPath;                    /**< the path of that class when it is known */
    CORE::CString m_sourcePath;                   /**< the path of the object in the pack */
    CORE::CDataNode m_payload;                    /**< the document of the kind, in a deterministic order */
    CAssetReference::TReferenceVector m_references;   /**< the files the payload names: meshes, textures, fonts, other data objects (targets as VFS paths while the importer fills them) */

    CAssetDataObject( void );

    /** The name and the kind are set; the class and the source path are optional */
    CAssetDataObject( const CORE::CString& objectName, const CORE::CString& objectKind );

    /** Whether the kind is one of the vocabulary above */
    static bool IsKnownKind( const CORE::CString& kind );

    /** Whether objects of the kind only serve the programs that show and edit assets: a cooker writes no file for them */
    static bool IsEditorOnlyKind( const CORE::CString& kind );

    /** { name, kind, className?, classPath?, sourcePath?, payload, references? }, as the sidecar holds it */
    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what Serialize() writes; false when the node has no name or no kind, the object is left alone then */
    bool Deserialize( const CORE::CDataNode& node );

    /** { format "gupassetdata", version, kind, name, className?, source?, payload }: the document of the generic cooked file */
    void BuildDocument( CORE::CDataNode& document ) const;

    /** Reads what BuildDocument() writes; false for another format, a version this reader does not know or a document without a name or a kind */
    bool ParseDocument( const CORE::CDataNode& document );

    /** Writes the list as an array child 'name' of 'parent', in the order of the list */
    static void SerializeList( const TDataObjectVector& objects, CORE::CDataNode& parent, const char* name );

    /** Reads the array child 'name' of 'parent'; an absent list gives an empty result. False when an entry cannot be read */
    static bool DeserializeList( const CORE::CDataNode& parent, const char* name, TDataObjectVector& objects );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETDATAOBJECT_H ? */
