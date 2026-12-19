/*
 *  assetpluginUNREAL: Tagged properties of an export as data of the GUCEF data form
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALDATAEXPORTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALDATAEXPORTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETDATAOBJECT_H
#include "AssetConverterLib_CAssetDataObject.h"
#define ASSETCONVERTERLIB_CASSETDATAOBJECT_H
#endif /* ASSETCONVERTERLIB_CASSETDATAOBJECT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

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
 *  Turns the tagged properties of an export (the tree of CUnrealPropertyReader) into the GUCEF data form of a data object payload:
 *  one property node per property, an unnamed child of an array node, with the attributes "name" (the friendly name: the
 *  "_<n>_<GUID>" suffix that Blueprint structures add to member names is removed) and "type", and the value as the attribute
 *  "value" for a number, a boolean or a string and as the child "value" for anything composed.
 *
 *  The types: bool, int, int64, float, double, string, name (None is empty), text (the string only: the key, namespace and flags of
 *  the text are editor data and are dropped), enum, struct, array, set, map, ref, softRef, guid, vector2, vector3, vector4,
 *  rotator, quat, colour, transform.
 *  - enum: the child value has the attributes "enum" (the name of the enumeration), "value" (the entry, without the enumeration
 *    in front) and, once ResolveEnumDisplays() ran over a scene that holds the enumeration, "display" (its display text).
 *  - struct: the attribute "struct" names the structure, the child value is an array of property nodes; a structure of the engine
 *    with a type of its own (Vector, Rotator, LinearColor, Quat, Transform, Guid, ...) is a property of that type: vector3 and
 *    rotator and quat as an array of floats in the order x, y, z (pitch, yaw, roll; x, y, z, w), colour as r, g, b, a in 0..1,
 *    transform as an object with the children rotation, translation and scale3D. The numbers keep the units and axes of the source
 *    (centimetres, Z up); the attribute "space" with the value "source" says so.
 *  - array and set: the attribute "elementType", the child value is an array of property nodes without a name.
 *  - map: the attributes "keyType" and "valueType", the child value is an array of entries, each an object with the property nodes
 *    named "key" and "value".
 *  - ref: the child value has the attributes "kind" (the id of an asset kind, CAssetKindRegistry::GetKindId()), "path" (the file in
 *    the pack), "object" (the object inside that file) and "dataKind" (the kind of the data object it names); a reference to
 *    engine content, or to a package that is not in the pack, has the attribute "engine" or "unresolved" with the object path
 *    instead of "kind" and "path". A null reference has no child value. softRef is the same for a path that is held as text.
 *  The values that the editor stores only when they differ from the class defaults are the only ones that are there; a property
 *  that could not be read is not exported and the notes name it.
 *
 *  Every file the properties name is added to GetReferences() once.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealDataExporter
{
    public:

    /** The package is read for the sub objects that the properties name and for the classes of imports, the resolver finds the files of the pack */
    CUnrealDataExporter( CUnrealPackage& package, const CUnrealObjectPathResolver& resolver );

    ~CUnrealDataExporter();

    /**
     *  Exports every property that is a child of 'properties' as a property node child of 'out' (an array node). False when a
     *  property was left out because it could not be exported; the others are exported and the notes tell which.
     */
    bool ExportProperties( const CORE::CDataNode& properties, CORE::CDataNode& out );

    /**
     *  Reads the tagged properties of an export and fills 'out' as an object data object: name, kind "object", the class and the
     *  path of the class, the payload with the array "properties" and the references. The source path is the business of the caller.
     */
    bool ExportObject( UInt32 exportIndex, ASSETCONVERTER::CAssetDataObject& out );

    /**
     *  The value of the default of a variable that the editor stores as export text, set on 'property' as the attribute or
     *  child "default" according to its type attributes ("type", "elementType", "struct", "enum", "valueType", "valueStruct",
     *  "valueEnum"). Text that cannot be typed is kept as the attribute "defaultText". The empty text and "None" give no default.
     */
    void ExportDefaultText( const CORE::CString& text, CORE::CDataNode& property );

    /** What could not be exported or was exported with a loss, one text per case */
    const CORE::CString::StringVector& GetNotes( void ) const;

    /** The files the exported values name */
    const ASSETCONVERTER::CAssetReference::TReferenceVector& GetReferences( void ) const;

    /** Adds the unnamed property node of the given type as child of 'parent' (an array node) */
    static CORE::CDataNode* AddPropertyNode( CORE::CDataNode& parent, const CORE::CString& name, const CORE::CString& type );

    /** The name of a member as the designer wrote it: "Speed_12_0123456789ABCDEF0123456789ABCDEF" gives "Speed" */
    static CORE::CString GetFriendlyName( const CORE::CString& name );

    /** "E_State::NewEnumerator2" gives the enumeration "E_State" and the entry "NewEnumerator2"; text without "::" has no enumeration */
    static void SplitEnumText( const CORE::CString& text, CORE::CString& enumName, CORE::CString& entry );

    /** The last element of an object path: "/Game/Dir/Pack.Name:Sub" gives "Sub", "/Game/Dir/Pack.Name" gives "Name" */
    static CORE::CString GetObjectName( const CORE::CString& path );

    /**
     *  The data type of a structure of the engine that has a type of its own ("vector3" for Vector, "colour" for LinearColor, ...),
     *  empty for any other structure
     */
    static CORE::CString GetDataTypeOfStruct( const CORE::CString& structName );

    /**
     *  The kind of the file that holds objects of an engine class: the id of the asset kind, the kind of the data object when it is
     *  one and the relation a reference records. False for a class that is not known; the id is then "other" and the relation "dependsOn".
     */
    static bool GetKindOfClass( const CORE::CString& className, CORE::CString& kindId, CORE::CString& dataKind, CORE::CString& relation );

    /**
     *  The enumeration values of every payload whose enumeration is one of the enum data objects of the list get the attribute
     *  "display" (the display text of the entry). Returns the number of values that were completed.
     */
    static UInt32 ResolveEnumDisplays( ASSETCONVERTER::CAssetDataObject::TDataObjectVector& objects );

    private:

    CUnrealDataExporter( const CUnrealDataExporter& src );              /**< not implemented */
    CUnrealDataExporter& operator=( const CUnrealDataExporter& src );   /**< not implemented */

    /** Sets the type of the property node and its value from the source node; false when the type cannot be exported */
    bool ExportValue( const CORE::CDataNode& source, const CORE::CString& typeText, CORE::CDataNode& property );

    bool ExportStruct( const CORE::CDataNode& source, const CORE::CString& structName, CORE::CDataNode& property );

    bool ExportContainer( const CORE::CDataNode& source, const CORE::CString& kind, const CORE::CString& typeText, CORE::CDataNode& property );

    bool ExportPackedArray( const CORE::CDataNode& source, const CORE::CString& elementKind, CORE::CDataNode& property );

    void ExportEnum( const CORE::CString& declaredEnum, const CORE::CString& text, CORE::CDataNode& property );

    void ExportReference( const CORE::CDataNode& source, bool isSoft, CORE::CDataNode& property );

    void ExportPath( const CORE::CString& path, const CORE::CString& className, CORE::CDataNode& reference );

    void AddReference( const CORE::CString& relation, const CORE::CString& vfsPath, const CORE::CString& original );

    void AddNote( const CORE::CString& note );

    private:

    CUnrealPackage* m_package;
    const CUnrealObjectPathResolver* m_resolver;
    CORE::CString::StringVector m_notes;
    ASSETCONVERTER::CAssetReference::TReferenceVector m_references;
    CORE::CString::StringSet m_unresolved;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALDATAEXPORTER_H ? */
