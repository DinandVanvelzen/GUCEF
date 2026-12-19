/*
 *  assetcookerOGRECOMMON: shared by the asset cookers of the Ogre lines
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOKCONTEXT_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOKCONTEXT_H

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

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#include "assetcookerOGRECOMMON_macros.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETKINDREGISTRY_H
#include "AssetConverterLib_CAssetKindRegistry.h"
#define ASSETCONVERTERLIB_CASSETKINDREGISTRY_H
#endif /* ASSETCONVERTERLIB_CASSETKINDREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#include "assetcookerOGRECOMMON_COutputNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOKSTEPREGISTRY_H
#include "assetcookerOGRECOMMON_CDataObjectCookStepRegistry.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOKSTEPREGISTRY_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOKSTEPREGISTRY_H ? */


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What a data object cook step (CIDataObjectCookStep) writes its files with: the names of the files of the asset, the
 *  codec of the data node files, the files written so far and the cooked names of the files a payload refers to.
 *
 *  The data node files are "<name>.<kind>.<codec>": the codec is the data store codec that the registry holds under the last
 *  extension ("json", "dnc", ...), chosen by the setting "dataCodec" of the cook settings (default "json").
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CDataObjectCookContext
{
    public:

    /**
     *  Receives a cooked file: the resource name, its bytes and the resource names of the files it references. False when
     *  it cannot be written.
     */
    typedef bool ( *TFileCallback )( void* context, const CORE::CString& name, const CORE::CDynamicBuffer& bytes, const CORE::CString::StringVector& references );

    /**
     *  'assetPath': the path of the asset in the pack, which the references of its own data objects name; 'codecName': the
     *  extension of the data node files; 'steps': the cook steps, which tell the extension of the files of a kind; 'addFile'
     *  receives every file
     */
    CDataObjectCookContext( OGRECOMMON::COutputNames& names                         ,
                            const CDataObjectCookStepRegistry& steps    ,
                            const CORE::CString& resourcePath           ,
                            const CORE::CString& assetPath              ,
                            const CORE::CString& codecName              ,
                            ASSETCONVERTER::CConversionReport& report   ,
                            TFileCallback addFile                       ,
                            void* callbackContext                       ,
                            const CORE::CString& sourceName             );

    ~CDataObjectCookContext();

    /** The name the report entries of the cook have */
    const CORE::CString& GetSourceName( void ) const;

    const CORE::CString& GetResourcePath( void ) const;

    const CORE::CString& GetAssetPath( void ) const;

    const CORE::CString& GetCodecName( void ) const;

    OGRECOMMON::COutputNames& GetNames( void );

    ASSETCONVERTER::CConversionReport& GetReport( void );

    /** "<asset folder>/<name>.<kind extension>.<codec>", unique among the files of the asset */
    CORE::CString MakeFileName( const CORE::CString& objectName, const CORE::CString& kindExtension );

    /** Writes the document with the codec of the file name; 'references' are the resource names of the files it names. False when it cannot be written */
    bool WriteDocument( const CORE::CString& fileName, const CORE::CDataNode& document, const CORE::CString::StringVector& references );

    /** Writes bytes that a step made itself (a font, an image); 'references' as above */
    bool WriteBytes( const CORE::CString& fileName, const CORE::CDynamicBuffer& bytes, const CORE::CString::StringVector& references );

    /** Tells that the data object 'objectName' of this asset is cooked into 'fileName', for the references that name it */
    void SetObjectFile( const CORE::CString& objectName, const CORE::CString& fileName );

    /**
     *  The resource name of the cooked file a reference names, or empty when it cannot be derived from the reference: a
     *  model, scene or prefab asset is its cooked scene, a data object, a set of input bindings, a behaviour tree or a UI
     *  layout is its data node file ('dataKind' names the kind of the data object when it is known, which selects the
     *  extension its cook step writes). 'objectName' is the data object the reference names inside the file, empty for
     *  the file as a whole.
     */
    CORE::CString GetCookedName( const CORE::CString& kindId, const CORE::CString& path, const CORE::CString& objectName, const CORE::CString& dataKind ) const;

    /**
     *  Sets "cooked" on every reference node of the payload (a node with the attributes "kind", the id of an asset kind, and
     *  "path"); 'cookedNames' receives the cooked names found, once each, and 'unresolved' the references without one
     *  ("<kind> <path>"), once each.
     */
    void ResolveReferences( CORE::CDataNode& payload, CORE::CString::StringVector& cookedNames, CORE::CString::StringVector& unresolved ) const;

    /** The resource names of the files written so far, in the order they were written */
    const CORE::CString::StringVector& GetFiles( void ) const;

    private:

    void ResolveNode( CORE::CDataNode& node, CORE::CString::StringVector& cookedNames, CORE::CString::StringVector& unresolved ) const;

    CORE::CString GetExtensionOfDataKind( const CORE::CString& dataKind, ASSETCONVERTER::EAssetKind kind ) const;

    CDataObjectCookContext( const CDataObjectCookContext& src );              /**< not implemented */
    CDataObjectCookContext& operator=( const CDataObjectCookContext& src );   /**< not implemented */

    private:

    typedef GUCEF::map< CORE::CString, CORE::CString > TNameMap;

    OGRECOMMON::COutputNames& m_names;
    CORE::CString m_resourcePath;
    CORE::CString m_assetPath;
    CORE::CString m_codecName;
    ASSETCONVERTER::CConversionReport& m_report;
    TFileCallback m_addFile;
    void* m_callbackContext;
    const CDataObjectCookStepRegistry& m_steps;
    ASSETCONVERTER::CAssetKindRegistry m_kinds;
    TNameMap m_objectFiles;
    CORE::CString::StringVector m_files;
    CORE::CString m_sourceName;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOKCONTEXT_H ? */
