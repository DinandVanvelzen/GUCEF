/*
 *  the reader of the LightingDataAsset and the LightProbes of a Unity scene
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYLIGHTINGDATAREADER_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYLIGHTINGDATAREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#include "assetpluginUNITY_macros.h"
#define GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_MACROS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLFILE_H
#include "assetpluginUNITY_CUnityYamlFile.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLFILE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLFILE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYLIGHTINGDATA_H
#include "assetpluginUNITY_CUnityLightingData.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYLIGHTINGDATA_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYLIGHTINGDATA_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYLIGHTPROBES_H
#include "assetpluginUNITY_CUnityLightProbes.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYLIGHTPROBES_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYLIGHTPROBES_H ? */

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
 *  Reads the LightingDataAsset (class 1120) and the LightProbes object (class 258) of a Unity file, text or binary (the
 *  documents of a CUnitySerializedFileReader look the same). The fields are read by name and used when they are there,
 *  never selected by a version number; a fixed array of numbers ("sh", "indices", "neighbors") is read as the members
 *  "name[i]", "name[ i]" and "name[ i ]" of a text file or as a sequence. What the file has that is not converted (the
 *  Enlighten data of the realtime GI) is counted in CUnityLightingData::notes.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityLightingDataReader
{
    public:

    static const Int32 LightingDataClassId = 1120;
    static const Int32 LightProbesClassId = 258;

    /**
     *  Reads the first LightingDataAsset of the file and, when it names a LightProbes object of the same file or the file
     *  has one, the probes. False with 'problem' when the file has no LightingDataAsset or an array does not have the
     *  size its members need
     */
    static bool Read( const CUnityYamlFile& file, CUnityLightingData& lighting, CUnityLightProbes& probes, CORE::CString& problem );

    /** Reads the body of a LightProbes object */
    static bool ReadProbes( const CORE::CDataNode& body, CUnityLightProbes& probes, CORE::CString& problem );

    /**
     *  The 'count' numbers of the fixed array member 'name' of the mapping (the forms above); false when the member is not
     *  there in any form or has fewer numbers
     */
    static bool GetFixedArray( const CORE::CDataNode& mapping, const CORE::CString& name, UInt32 count, Float32* values );

    private:

    CUnityLightingDataReader( void );
    ~CUnityLightingDataReader();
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

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYLIGHTINGDATAREADER_H ? */
