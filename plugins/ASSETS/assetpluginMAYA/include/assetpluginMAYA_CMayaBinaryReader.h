/*
 *  assetpluginMAYA: CMayaBinaryReader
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

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYABINARYREADER_H
#define GUCEF_ASSETPLUGIN_MAYA_CMAYABINARYREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYASCENE_H
#include "assetpluginMAYA_CMayaScene.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYASCENE_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYASCENE_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYACOMMANDEXECUTOR_H
#include "assetpluginMAYA_CMayaCommandExecutor.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYACOMMANDEXECUTOR_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYACOMMANDEXECUTOR_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_MACROS_H
#include "assetpluginMAYA_macros.h"
#define GUCEF_ASSETPLUGIN_MAYA_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAYA {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads a Maya binary file (.mb, an IFF file with big endian numbers): decodes the forms and chunks that stand for the
 *  commands of a scene and has a CMayaCommandExecutor execute them.
 *
 *  Layout: a form "Maya" holds the form "HEAD" (version, units, file information, required plug-ins), one form per node
 *  (the type of the form is the code of the node type: "XFRM" transform, "DMSH" mesh, ...), forms "SLCT" (a selection
 *  followed by attribute values of the selected node) and a form "CONS" with a form "CONN" (connections). A node form
 *  starts with a chunk "CREA": a flag byte, the name, the name of the parent when there is one, and for newer files a
 *  16 byte node id. The other chunks of a node form are attribute values: the plug name without the dot, a flag byte, an
 *  optional element count (flag bit 3) and the value ("DBLE", "DBL2", "DBL3" doubles, "FLT2", "FLT3" floats, "STR "
 *  a string, "MATR" 16 doubles, "I32#" integers, "STR#" a count and strings, "CMPD" a compound value, "MESH" the
 *  geometry of a polygon mesh).
 *
 *  Values are in the internal units of Maya (centimetres, radians, ticks of 1/6000 s): the scene gets those units, the
 *  units of the user interface that the header names are not applied.
 *
 *  What is not decoded is counted and reported by name: node types without a known code, compound values other than
 *  animation keys, attribute declarations, relationships and chunks of an unknown tag.
 */
class GUCEF_ASSETPLUGIN_MAYA_EXPORT_CPP CMayaBinaryReader
{
    public:

    CMayaBinaryReader( CMayaScene& scene, ASSETCONVERTER::CConversionReport& report, const CORE::CString& sourcePath );

    ~CMayaBinaryReader();

    /** Decodes the file; false when it is no IFF file or holds no command that builds a scene */
    bool Read( const UInt8* data, UInt64 size );

    private:

    CMayaBinaryReader( const CMayaBinaryReader& src );
    CMayaBinaryReader& operator=( const CMayaBinaryReader& src );

    void DecodeHeaderChunk( UInt32 tag, const UInt8* data, UInt64 size, CMayaCommandExecutor& executor );

    void DecodeCreate( UInt32 formType, const UInt8* data, UInt64 size, CMayaCommandExecutor& executor );

    void DecodeConnection( UInt32 tag, const UInt8* data, UInt64 size, CMayaCommandExecutor& executor );

    void DecodeAttribute( UInt32 tag, const UInt8* data, UInt64 size, CMayaCommandExecutor& executor );

    bool DecodeMesh( const UInt8* data, UInt64 size, CMayaCommandExecutor& executor );

    void CountUndecoded( const CORE::CString& what );

    CMayaScene& m_scene;
    ASSETCONVERTER::CConversionReport& m_report;
    CORE::CString m_sourcePath;
    GUCEF::map< CORE::CString, UInt32 > m_undecoded;
    GUCEF::map< CORE::CString, UInt32 > m_unknownNodeTypes;
    UInt32 m_damaged;
    UInt32 m_meshesUndecoded;
    UInt32 m_meshesDecoded;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAYA */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYABINARYREADER_H ? */
