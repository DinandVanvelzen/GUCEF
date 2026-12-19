/*
 *  assetpluginUNITY: GUCEF asset converter plugin that reads Unity packages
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYSERIALIZEDFILEREADER_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYSERIALIZEDFILEREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLFILE_H
#include "assetpluginUNITY_CUnityYamlFile.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLFILE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLFILE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads the binary form in which the Unity editor saves assets, scenes and prefabs when the serialization mode of the
 *  project is "Mixed" or "Force Binary": a SerializedFile (format versions 9 to 22 and later) with the type trees of its
 *  classes. Every object becomes a document of a CUnityYamlFile in the form the YAML reader gives the text form of the
 *  same object, so that the readers of the plugin take either:
 *
 *  - the class ID of the type, the path ID as the file ID, "stripped" for the stripped types (placeholders of the
 *    objects of prefab instances), the name of the root of the type tree as the type name;
 *  - numbers and texts as texts (floats as ParseFloat() reads them, bools as 0 and 1), structures as mappings, arrays
 *    as sequences, arrays of bytes and TypelessData as hexadecimal texts, a pair whose first member is a text as a
 *    mapping with that text as its key, GUIDs as their 32 hexadecimal digits, and "serializedVersion" for the types of
 *    a version above 1;
 *  - a PPtr as {fileID, guid, type}: the GUID and type of its external file, only fileID for an object of the file;
 *  - an array of numbers of more than one byte with at least BlobArrayMinCount elements as one node of type
 *    GUCEF_DATATYPE_BINARY_BLOB holding the elements little endian, with the attributes "elementType" (the type name of
 *    the type tree) and "count" (CUnityYamlReader::GetInt16Array() and its siblings read this form, a sequence and a
 *    hexadecimal text alike).
 *
 *  An object whose bytes do not fit its type tree keeps what was read; the reading goes on with the next object and
 *  the first such object is the problem. A file without type trees (a player build) cannot be read.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnitySerializedFileReader
{
    public:

    /** Arrays of numbers wider than a byte with at least this many elements are kept as one binary node */
    static const UInt32 BlobArrayMinCount = 65536;

    /** Whether the bytes start with the header of a SerializedFile of a known format version */
    static bool IsSerializedFile( const char* data, UInt32 byteSize );

    /** Reads the file; false when an object could not be read ('problem' names the first), the others are in 'file' */
    static bool Parse( const char* data, UInt32 byteSize, CUnityYamlFile& file, CORE::CString& problem );

    /** The text of a GUID of 16 bytes as Unity writes it: per byte the low then the high hexadecimal digit */
    static CORE::CString GuidToString( const UInt8* bytes );

    private:

    CUnitySerializedFileReader( void );
    ~CUnitySerializedFileReader();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYSERIALIZEDFILEREADER_H ? */
