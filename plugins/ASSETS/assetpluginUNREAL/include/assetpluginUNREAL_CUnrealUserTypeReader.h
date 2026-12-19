/*
 *  assetpluginUNREAL: Enumerations and structures that a designer defined in the editor, as data objects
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALUSERTYPEREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALUSERTYPEREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALDATAEXPORTER_H
#include "assetpluginUNREAL_CUnrealDataExporter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALDATAEXPORTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALDATAEXPORTER_H ? */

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
 *  Reads the types that the editor stores as assets of their own and the variables that Blueprints and structures declare.
 *
 *  UserDefinedEnum: the tagged properties hold the display names (DisplayNameMap, entry name to text); the entries themselves are in the
 *  native part after the properties: an int32 that tells whether a GUID follows (and the GUID), the number of entries, per entry a
 *  name ("<Enum>::<Entry>") and an int64 value, and a byte with the form of the enumeration. The layouts of older packages (names
 *  without values, no byte of the form) are tried when the first does not end exactly at the end of the export; when none does the
 *  entries are those of the DisplayNameMap in order and the note says so. The entry "<Enum>_MAX" that the editor adds is not an entry.
 *  The data object has the payload array "entries", each an object with the attributes "name" (as the properties that use the
 *  enumeration write it), "display" and "value".
 *
 *  UserDefinedStruct: the members are the VariablesDescriptions of the editor data sub object (EditorData) with their friendly name,
 *  type and default value (export text, typed through CUnrealDataExporter::ExportDefaultText()). The payload is the array "fields" of
 *  property nodes. A structure whose package has no editor data (a cooked package) has no member list: the reader fails with the
 *  reason. The default instance that the native part of the export holds is not read.
 *
 *  Pin types: a variable's category (bool, int, int64, real, float, double, name, string, text, byte, enum, struct, object, class,
 *  softobject, softclass, interface), sub category, the object of the sub category and the container (None, Array, Set, Map with the
 *  value type of the map) become the attributes "type", "elementType", "keyType", "valueType", "struct", "enum", "baseClass" and
 *  "class" of the property node, as CUnrealDataExporter describes them for values.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealUserTypeReader
{
    public:

    CUnrealUserTypeReader( CUnrealPackage& package, CUnrealDataExporter& exporter );

    ~CUnrealUserTypeReader();

    /** Fills 'out' (name, kind enum, class, payload) from the UserDefinedEnum export */
    bool ReadEnum( UInt32 exportIndex, ASSETCONVERTER::CAssetDataObject& out );

    /** Fills 'out' (name, kind struct, class, payload) from the UserDefinedStruct export and its editor data */
    bool ReadStruct( UInt32 exportIndex, ASSETCONVERTER::CAssetDataObject& out );

    /**
     *  The variable descriptions (the children of the array property VariablesDescriptions or NewVariables) as property nodes
     *  appended to 'out'. A Blueprint description holds its type in the struct VarType, a structure description in the member
     *  itself; 'isBlueprintForm' selects.
     */
    void ReadVariables( const CORE::CDataNode& descriptions, bool isBlueprintForm, CORE::CDataNode& out );

    const CORE::CString& GetError( void ) const;

    const CORE::CString::StringVector& GetNotes( void ) const;

    private:

    CUnrealUserTypeReader( const CUnrealUserTypeReader& src );              /**< not implemented */
    CUnrealUserTypeReader& operator=( const CUnrealUserTypeReader& src );   /**< not implemented */

    /** Reads the entries of the native part of an enumeration export; false when no layout ends at the end of the export */
    bool ReadEnumTail( CUnrealArchiveReader& reader, const CORE::CString& enumName, GUCEF::vector< CORE::CString >& names, GUCEF::vector< Int64 >& values );

    void AddNote( const CORE::CString& note );

    private:

    CUnrealPackage* m_package;
    CUnrealDataExporter* m_exporter;
    CORE::CString m_error;
    CORE::CString::StringVector m_notes;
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALUSERTYPEREADER_H ? */
