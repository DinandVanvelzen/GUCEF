/*
 *  AssetConverterLib: the references of vector drawings, which name fonts and other drawings relative to their own folder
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDDRAWINGREFERENCECODEC_H
#define ASSETCONVERTERLIB_CPACKBUILDDRAWINGREFERENCECODEC_H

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

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDREFERENCECODEC_H
#include "AssetConverterLib_CIPackBuildReferenceCodec.h"
#define ASSETCONVERTERLIB_CIPACKBUILDREFERENCECODEC_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDREFERENCECODEC_H ? */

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

/** The references of vector drawings, which name fonts and other drawings relative to their own folder. */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildDrawingReferenceCodec : public CIPackBuildReferenceCodec
{
    public:

    CPackBuildDrawingReferenceCodec( void );

    virtual ~CPackBuildDrawingReferenceCodec() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool FindReferences( const CORE::CDynamicBuffer& file, const TPackProjectIndexReferenceVector& declarations, TPackBuildReferenceVector& references, CORE::CString& reason ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString EncodeValue( const CORE::CString& value ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool MakeRemoveEdits( const CORE::CDynamicBuffer& file, const TPackBuildReferenceVector& removed, TPackBuildReferenceEditVector& edits, CORE::CString& reason ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool MakeAlsoEdits( const CORE::CDynamicBuffer& file, const CPackBuildReference& reference, const CORE::CDataNode& values, TPackBuildReferenceEditVector& edits, CORE::CString& reason ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CPackBuildDrawingReferenceCodec( const CPackBuildDrawingReferenceCodec& src );              /**< not implemented */
    CPackBuildDrawingReferenceCodec& operator=( const CPackBuildDrawingReferenceCodec& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDDRAWINGREFERENCECODEC_H ? */
