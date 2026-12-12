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

#ifndef ASSETCONVERTERLIB_CDATAFILECODEC_H
#define ASSETCONVERTERLIB_CDATAFILECODEC_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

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
 *  The data node files of the converter: "<name>.<kind>.<codec>". The codec is the data store codec (DStoreCodec) that the
 *  registry holds under the last extension of the file name ("json", "dnc", "yaml", ...): a cooked pack may hold the files as
 *  binary data node files, so nothing here assumes a text format. The deterministic JSON writer (CCanonicalJson) is the
 *  writer of the "json" codec, so the same tree gives the same bytes; other codecs write what they write.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CDataFileCodec
{
    public:

    /** The codec name of a file name: its last extension in lower case, without the dot; empty when it has none */
    static CORE::CString GetCodecName( const CORE::CString& fileName );

    /** Whether the registry holds a codec under the last extension of the file name */
    static bool IsCodecAvailable( const CORE::CString& fileName );

    /** "<name>.<kind>.<codec>" */
    static CORE::CString MakeFileName( const CORE::CString& name, const CORE::CString& kindExtension, const CORE::CString& codecName );

    /** The bytes of the tree as the codec of the file name writes them, appended to 'bytes'. False when there is no such codec or it cannot write the tree */
    static bool ToBuffer( const CORE::CDataNode& tree, const CORE::CString& fileName, CORE::CDynamicBuffer& bytes );

    /** Reads bytes that the codec of the file name wrote; the members of the top object become those of 'tree'. False when there is no such codec or it cannot read them */
    static bool FromBuffer( const CORE::CDynamicBuffer& bytes, const CORE::CString& fileName, CORE::CDataNode& tree );

    /** Writes the tree to a file of the VFS, replacing it; the folder is made when it is not there */
    static bool Store( const CORE::CString& vfsPath, const CORE::CDataNode& tree );

    /** Reads a file of the VFS; the members of the top object become those of 'tree' */
    static bool Load( const CORE::CString& vfsPath, CORE::CDataNode& tree );

    private:

    CDataFileCodec( void );
    ~CDataFileCodec();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CDATAFILECODEC_H ? */
