/*
 *  gucefLIGHTBAKE: GUCEF module providing baked lighting: UV atlas generation, path traced lightmaps, light probes and reflection probes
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

#ifndef GUCEF_ANIMATION_CCHUNKLISTIO_H
#define GUCEF_ANIMATION_CCHUNKLISTIO_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CBINARYWIREREADER_H
#include "gucefCORE_CBinaryWireReader.h"
#define GUCEF_CORE_CBINARYWIREREADER_H
#endif /* GUCEF_CORE_CBINARYWIREREADER_H ? */

#ifndef GUCEF_CORE_CBINARYWIREWRITER_H
#include "gucefCORE_CBinaryWireWriter.h"
#define GUCEF_CORE_CBINARYWIREWRITER_H
#endif /* GUCEF_CORE_CBINARYWIREWRITER_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/**
 *  The lists of the chunked binary forms of definitions (.guprig, .gupcloth): a list is a UInt32 count (little
 *  endian) followed by its items, 16 and 32 bit integers little endian, floats IEEE 754 little endian, strings as
 *  CBinaryWireWriter writes them. The readers check the count against the bytes left, so damaged data never
 *  makes them allocate more than the data can hold.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CChunkListIo
{
    public:

    typedef GUCEF::vector< Float32 > TFloat32Vector;
    typedef GUCEF::vector< UInt16 > TUInt16Vector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    static void WriteFloats( CORE::CBinaryWireWriter& writer, const TFloat32Vector& values );
    static void WriteUInt16s( CORE::CBinaryWireWriter& writer, const TUInt16Vector& values );
    static void WriteUInt32s( CORE::CBinaryWireWriter& writer, const TUInt32Vector& values );
    static void WriteStrings( CORE::CBinaryWireWriter& writer, const CORE::CString::StringVector& values );

    static bool ReadFloats( CORE::CBinaryWireReader& reader, TFloat32Vector& values );
    static bool ReadUInt16s( CORE::CBinaryWireReader& reader, TUInt16Vector& values );
    static bool ReadUInt32s( CORE::CBinaryWireReader& reader, TUInt32Vector& values );
    static bool ReadStrings( CORE::CBinaryWireReader& reader, CORE::CString::StringVector& values );

    private:

    CChunkListIo( void );                                           /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CCHUNKLISTIO_H ? */
