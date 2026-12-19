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
 *  Reads a Maya binary file (.mb): decodes the chunks that stand for the commands of a scene (the version and the units of the
 *  header, file information, required plug-ins, node creation, selection, attribute values and connections) and has a
 *  CMayaCommandExecutor execute them. The values of the attributes that Maya stores as chunks of a layout that is not
 *  decoded (the topology of polygon meshes) are counted and reported, not converted.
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

    bool DecodeAttribute( const UInt8* data, UInt64 size, CMayaCommandExecutor& executor );

    CMayaScene& m_scene;
    ASSETCONVERTER::CConversionReport& m_report;
    CORE::CString m_sourcePath;
    GUCEF::map< CORE::CString, UInt32 > m_undecodedTags;
    GUCEF::map< CORE::CString, UInt32 > m_undecodedTypes;
    UInt32 m_damaged;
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
