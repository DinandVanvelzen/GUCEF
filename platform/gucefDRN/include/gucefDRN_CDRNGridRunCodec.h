/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#ifndef GUCEF_DRN_CDRNGRIDRUNCODEC_H
#define GUCEF_DRN_CDRNGRIDRUNCODEC_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

#ifndef GUCEF_DRN_CDRNVARIANTCODEC_H
#include "gucefDRN_CDRNVariantCodec.h"
#define GUCEF_DRN_CDRNVARIANTCODEC_H
#endif /* GUCEF_DRN_CDRNVARIANTCODEC_H ? */

#ifndef GUCEF_CORE_DATATABLETYPES_H
#include "gucefCORE_DataTableTypes.h"
#define GUCEF_CORE_DATATABLETYPES_H
#endif /* GUCEF_CORE_DATATABLETYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What a run of a delta says about its keys */
enum TDRNGridRunKind
{
    DRN_GRIDRUN_VALUES      = 0,    /**< a value per key follows */
    DRN_GRIDRUN_REMOVED     = 1,    /**< the keys were removed */
    DRN_GRIDRUN_NOT_VISIBLE = 2,    /**< the subscriber does not get the keys at present; they exist */

    DRN_GRIDRUN_COUNT       = 3
};

/*-------------------------------------------------------------------------*/

/**
 *  The body of a delta in the format DRN_GRIDFORMAT_RUNS (DRN_FEATURE_GRID_RUNS): neighbouring keys share one header and
 *  their values follow without index and type.
 *
 *      body    := run*                                 up to the end of the message
 *      run     := varint gap, varint ( length << 2 | kind ), content
 *      gap     := keys left out since the end of the run before, for the first run the index of its first key
 *      content := ( [varint revision, varint writer], value )*     a run of kind DRN_GRIDRUN_VALUES, one per key
 *               | ( [varint revision, varint writer] )*            a run of kind DRN_GRIDRUN_REMOVED, one per key
 *
 *  Revision and writer are there in reliable deltas only. A body has at most MaxKeysWithoutContent keys in runs without
 *  content, all together: a reader refuses one with more, and a writer takes another delta. A value is written by the type both sides know since the setup:
 *
 *      BOOL, INT8, UINT8           1 byte
 *      INT16, UINT16               2 bytes, little endian
 *      INT32, UINT32, DATE         4 bytes
 *      INT64, UINT64, TIMESTAMP    8 bytes
 *      FLOAT32, FLOAT64            4, 8 bytes; quantised: zig-zag varint of the value times 10^precision, and for what
 *                                  that cannot hold (no number, infinite, too large) the lowest Int64 and the 4, 8 bytes
 *      any other type              as CDRNVariantCodec writes it, with its type
 */
class GUCEF_DRN_EXPORT_CPP CDRNGridRunCodec
{
    public:

    /** @param position the index behind the run before, 0 for the first one; moved behind this run */
    static void WriteRun( CDRNWireWriter& writer, UInt32& position, UInt32 firstIndex, UInt32 length, TDRNGridRunKind kind );

    /** @return false for anything that is not well-formed */
    static bool ReadRun( CDRNWireReader& reader, UInt32& position, UInt32& firstIndex, UInt32& length, TDRNGridRunKind& kind );

    static void WriteValue( CDRNWireWriter& writer, CORE::TDataTableLogicalType type, const CORE::CVariant& value, const CDRNQuantisation& quantisation );

    static bool ReadValue( CDRNWireReader& reader, CORE::TDataTableLogicalType type, CORE::CVariant& value, const CDRNQuantisation& quantisation );

    /** Whether values of the type have a form of their own above; else they carry their type */
    static bool IsTypeKnown( CORE::TDataTableLogicalType type );

    /** The number of a type of its own as the publisher of a grid names it: the tag CDRNVariantCodec has for it, 0 for any other type */
    static UInt8 TypeToTag( CORE::TDataTableLogicalType type );

    /** DATATABLE_TYPE_UNSUPPORTED for 0 and for a tag that is not known */
    static CORE::TDataTableLogicalType TagToType( UInt8 tag );

    /** Whether floating point values are quantised. With a precision above 9 they are written in full */
    static bool IsQuantised( const CDRNQuantisation& quantisation );

    /**
     *  As CDRNVariantCodec writes it, for the format DRN_GRIDFORMAT_VALUES and the values of any type. What its quantised
     *  form cannot hold is written in full, which every reader takes
     */
    static void WriteVariant( CDRNWireWriter& writer, const CORE::CVariant& value, const CDRNQuantisation& quantisation );

    /** The most bytes of the header of a run */
    static const UInt32 MaxRunHeaderSize = 10;

    /** The most keys of a body that take no byte of their own: not visible, or removed in a delta that is not reliable */
    static const UInt32 MaxKeysWithoutContent = 256;

    private:

    CDRNGridRunCodec( void );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNGRIDRUNCODEC_H ? */
