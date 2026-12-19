/*
 *  assetpluginABC: CAbcPropertyHeader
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

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCPROPERTYHEADER_H
#define GUCEF_ASSETPLUGIN_ABC_CABCPROPERTYHEADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCMETADATA_H
#include "assetpluginABC_CAbcMetaData.h"
#define GUCEF_ASSETPLUGIN_ABC_CABCMETADATA_H
#endif /* GUCEF_ASSETPLUGIN_ABC_CABCMETADATA_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_MACROS_H
#include "assetpluginABC_macros.h"
#define GUCEF_ASSETPLUGIN_ABC_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_ABC_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace ABC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the header of a property of a compound property says: its name, whether it is a compound, a scalar or an array
 *  property, the type and extent of its values, and how many samples it has with the first and last that differ from
 *  the one before them (the writer stores only those; a property whose samples all equal the first has one stored sample).
 */
class GUCEF_ASSETPLUGIN_ABC_EXPORT_CPP CAbcPropertyHeader
{
    public:

    enum EKind
    {
        KIND_COMPOUND = 0,
        KIND_SCALAR      ,
        KIND_ARRAY
    };

    /** The plain data types in the order of their numbers in the file */
    enum EPod
    {
        POD_BOOLEAN = 0,
        POD_UINT8      ,
        POD_INT8       ,
        POD_UINT16     ,
        POD_INT16      ,
        POD_UINT32     ,
        POD_INT32      ,
        POD_UINT64     ,
        POD_INT64      ,
        POD_FLOAT16    ,
        POD_FLOAT32    ,
        POD_FLOAT64    ,
        POD_STRING     ,
        POD_WSTRING
    };

    CAbcPropertyHeader( void );

    ~CAbcPropertyHeader();

    const CORE::CString& GetName( void ) const;

    EKind GetKind( void ) const;

    EPod GetPod( void ) const;

    /** The number of numbers that make one value (3 for a vector) */
    UInt32 GetExtent( void ) const;

    UInt32 GetSampleCount( void ) const;

    UInt32 GetTimeSamplingIndex( void ) const;

    const CAbcMetaData& GetMetaData( void ) const;

    bool IsCompound( void ) const;

    bool IsScalar( void ) const;

    bool IsArray( void ) const;

    /** Whether every sample equals the first */
    bool IsConstant( void ) const;

    /** The size in bytes of one number of the type; 0 for strings */
    UInt32 GetPodByteSize( void ) const;

    /**
     *  The position among the children of the group of the property where the data of a sample is: samples before the first
     *  changed one share the first stored sample, samples after the last changed one the last stored. An array property
     *  has two children per sample (the values, then the dimensions), which the caller doubles.
     */
    bool GetStoredIndex( UInt64 sampleIndex, UInt64& storedIndex ) const;

    /**
     *  Reads the headers of a compound property from the data blob after its last child. 'timeSamplingCount' bounds the
     *  time sampling indices. False for a damaged blob, 'error' says how.
     */
    static bool ReadHeaders( const GUCEF::vector< UInt8 >& bytes, const GUCEF::vector< CAbcMetaData >& indexedMetaData, UInt32 timeSamplingCount, GUCEF::vector< CAbcPropertyHeader >& headers, CORE::CString& error );

    private:

    CORE::CString m_name;
    EKind m_kind;
    EPod m_pod;
    UInt32 m_extent;
    UInt32 m_sampleCount;
    UInt32 m_firstChangedIndex;
    UInt32 m_lastChangedIndex;
    UInt32 m_timeSamplingIndex;
    CAbcMetaData m_metaData;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ABC */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_ABC_CABCPROPERTYHEADER_H ? */
