/*
 *  vfspluginGUPPACK: GUCEF VFS plugin for the guppack asset package format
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

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKDECODER_H
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKDECODER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_CORE_CICODECINSTANCE_H
#include "gucefCORE_CICodecInstance.h"
#define GUCEF_CORE_CICODECINSTANCE_H
#endif /* GUCEF_CORE_CICODECINSTANCE_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_MACROS_H
#include "vfspluginGUPPACK_macros.h"
#define GUCEF_VFSPLUGIN_GUPPACK_MACROS_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A codec descriptor of a pack (a row of the CodecTable): the codec family and type name and the parameters.
 *  The reader and the writer resolve it through the GUCEF codec registry, the format carries no codec code.
 */
class GUCEF_VFSPLUGIN_GUPPACK_EXPORT_CPP CGupPackCodecDescriptor
{
    public:

    CGupPackCodecDescriptor( void );

    CORE::CString family;           /**< for example "CompressionCodec" */
    CORE::CString type;             /**< for example "deflate" */
    CORE::CValueList params;
    UInt8 paramsDigest[ 32 ];       /**< SHA-256 of the parameter block as stored, zero without parameters: part of the associated data of sealed blocks */
    bool isValid;
};

/*-------------------------------------------------------------------------*/

/**
 *  Decodes data with the codec of a descriptor. Input is fed in small slices and the output is checked after
 *  every slice against a limit, so that a hostile block cannot make the reader allocate more than a small
 *  multiple of the size the pack declares (decompression bombs).
 *  One decoder is used by one thread at a time.
 */
class GUCEF_VFSPLUGIN_GUPPACK_EXPORT_CPP CGupPackDecoder
{
    public:

    CGupPackDecoder( void );

    /** creates the codec instance; false if the codec is not available, GetError() says which */
    bool Init( const CGupPackCodecDescriptor& descriptor );

    /** whether Init() made the codec instance: a decoder that is used again (see CTRefCountedPool) keeps it */
    bool IsReady( void ) const;

    /**
     *  Feeds input to the decoder, appending decoded bytes to the output.
     *  @param first true for the first call of a message
     *  @param last true for the last call of a message
     *  @param maxTotalOutput the most bytes that the message may decode to in total, counted from the output
     *         that was already in the buffer when the message started at the first call
     */
    bool Feed( const void* data              ,
               UInt32 size                   ,
               bool first                    ,
               bool last                     ,
               UInt64 maxTotalOutput         ,
               CORE::CDynamicBuffer& output  );

    /** decodes one whole message into the output, which must have exactly the expected size afterwards */
    bool DecodeWhole( const void* data              ,
                      UInt32 size                   ,
                      UInt32 expectedOutputSize     ,
                      CORE::CDynamicBuffer& output  );

    const CORE::CString& GetError( void ) const;

    /** resolves and runs a descriptor in one call for data that is in memory */
    static bool DecodeWhole( const CGupPackCodecDescriptor& descriptor ,
                             const void* data                          ,
                             UInt32 size                               ,
                             UInt32 expectedOutputSize                 ,
                             CORE::CDynamicBuffer& output              ,
                             CORE::CString& error                      );

    private:

    CGupPackDecoder( const CGupPackDecoder& src );
    CGupPackDecoder& operator=( const CGupPackDecoder& src );

    CORE::CICodecInstancePtr m_instance;
    UInt32 m_outputAtStart;
    CORE::CString m_error;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKDECODER_H ? */
