/*
 *  codecspluginZSTD_TestApp: tests of the Zstd codec plugin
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

#ifndef GUCEF_ZSTD_TESTAPP_TESTSUPPORT_H
#define GUCEF_ZSTD_TESTAPP_TESTSUPPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CCODECREGISTRY_H
#include "CCodecRegistry.h"
#define GUCEF_CORE_CCODECREGISTRY_H
#endif /* GUCEF_CORE_CCODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace ZSTDTEST {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Buffer access which accepts at most a given number of bytes per write call,
 *  used to verify that the codec handles partial writes of its output
 */
class CPartialWriteBufferAccess : public GUCEF::CORE::CDynamicBufferAccess
{
    public:

    CPartialWriteBufferAccess( GUCEF::CORE::CDynamicBuffer& buffer, GUCEF::UInt32 maxBytesPerWrite );

    virtual GUCEF::UInt32 Write( const void* srcdata    ,
                                 GUCEF::UInt32 esize    ,
                                 GUCEF::UInt32 elements ) GUCEF_VIRTUAL_OVERRIDE;

    GUCEF::UInt32 GetPartialWriteCount( void ) const;

    private:

    GUCEF::UInt32 m_maxBytesPerWrite;
    GUCEF::UInt32 m_partialWriteCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Loads the codec plugin from the folder of the test application */
bool LoadCodecPlugin( void );

/** The codec of the given type from the "CompressionCodec" family, false when the plugin did not provide it */
bool GetCodec( const GUCEF::CORE::CString& codecType, GUCEF::CORE::CCodecRegistry::TICodecPtr& codec );

/** Synthetic input: runs of repeated text mixed with pseudo random bytes, so it compresses but not trivially. The seed varies the content */
void CreateCompressibleTestData( GUCEF::CORE::CDynamicBuffer& data, GUCEF::UInt32 size, GUCEF::UInt32 seed );

/** Synthetic input that does not compress */
void CreateRandomTestData( GUCEF::CORE::CDynamicBuffer& data, GUCEF::UInt32 size, GUCEF::UInt32 seed );

bool BuffersAreEqual( const GUCEF::CORE::CDynamicBuffer& a, const GUCEF::CORE::CDynamicBuffer& b );

/** Runs the whole input through the codec with the given parameters, one shot */
bool RunCodec( GUCEF::CORE::CCodecRegistry::TICodecPtr& codec     ,
               bool encode                                        ,
               const GUCEF::CORE::CDynamicBuffer& input           ,
               const GUCEF::CORE::CValueList& params              ,
               GUCEF::CORE::CDynamicBuffer& output                );

/** Appends little endian values, as the file formats of the tests write them */
void AppendUInt8( GUCEF::CORE::CDynamicBuffer& buffer, GUCEF::UInt8 value );
void AppendUInt16( GUCEF::CORE::CDynamicBuffer& buffer, GUCEF::UInt16 value );
void AppendUInt32( GUCEF::CORE::CDynamicBuffer& buffer, GUCEF::UInt32 value );
void AppendText( GUCEF::CORE::CDynamicBuffer& buffer, const char* text );

/*-------------------------------------------------------------------------*/

}; /* namespace ZSTDTEST */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ZSTD_TESTAPP_TESTSUPPORT_H ? */
