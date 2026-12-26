/*
 *  AssetConverterLib: finds and replaces references in one file format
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

#ifndef ASSETCONVERTERLIB_CIPACKBUILDREFERENCECODEC_H
#define ASSETCONVERTERLIB_CIPACKBUILDREFERENCECODEC_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTINDEXREFERENCE_H
#include "AssetConverterLib_CPackProjectIndexReference.h"
#define ASSETCONVERTERLIB_CPACKPROJECTINDEXREFERENCE_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTINDEXREFERENCE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDREFERENCE_H
#include "AssetConverterLib_CPackBuildReference.h"
#define ASSETCONVERTERLIB_CPACKBUILDREFERENCE_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDREFERENCE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDREFERENCEEDIT_H
#include "AssetConverterLib_CPackBuildReferenceEdit.h"
#define ASSETCONVERTERLIB_CPACKBUILDREFERENCEEDIT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDREFERENCEEDIT_H ? */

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
 *  Finds references in the bytes of a file and changes them. A codec works on the bytes, with their places, since the
 *  order of members, the types and the layout of a file do not survive a data tree (CDataNode sorts the scalar members of
 *  a JSON object).
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CIPackBuildReferenceCodec
{
    public:

    CIPackBuildReferenceCodec( void );

    virtual ~CIPackBuildReferenceCodec();

    virtual CORE::CString GetName( void ) const = 0;

    /** In the order of the file. A codec of a format that knows its references ignores the declarations */
    virtual bool FindReferences( const CORE::CDynamicBuffer& file, const TPackProjectIndexReferenceVector& declarations, TPackBuildReferenceVector& references, CORE::CString& reason ) const = 0;

    /** The value as the bytes that replace those of a reference */
    virtual CORE::CString EncodeValue( const CORE::CString& value ) const = 0;

    /** The edits that remove the entries of these references with what separates them from their neighbours */
    virtual bool MakeRemoveEdits( const CORE::CDynamicBuffer& file, const TPackBuildReferenceVector& removed, TPackBuildReferenceEditVector& edits, CORE::CString& reason ) const = 0;

    /** The edits that set other members of the entry of the reference, an attribute of 'values' each */
    virtual bool MakeAlsoEdits( const CORE::CDynamicBuffer& file, const CPackBuildReference& reference, const CORE::CDataNode& values, TPackBuildReferenceEditVector& edits, CORE::CString& reason ) const = 0;

    /** Bytes of a file as a text; they hold no zero byte */
    static CORE::CString ToText( const char* bytes, size_t length );

    /** The bytes of a text file, "start" behind a byte order mark; false for a file with a zero byte */
    static bool GetFileText( const CORE::CDynamicBuffer& file, const char*& text, UInt32& size, UInt32& start, CORE::CString& reason );

    private:

    CIPackBuildReferenceCodec( const CIPackBuildReferenceCodec& src );              /**< not implemented */
    CIPackBuildReferenceCodec& operator=( const CIPackBuildReferenceCodec& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< CIPackBuildReferenceCodec, MT::CMutex > TIPackBuildReferenceCodecPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CIPACKBUILDREFERENCECODEC_H ? */
