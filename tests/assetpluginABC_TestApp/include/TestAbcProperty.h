/*
 *  assetpluginABC_TestApp: a property of a synthetic Alembic archive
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

#ifndef GUCEF_ASSETPLUGIN_ABC_TESTAPP_TESTABCPROPERTY_H
#define GUCEF_ASSETPLUGIN_ABC_TESTAPP_TESTABCPROPERTY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A property as the test archive writer stores it: a compound with children, or a scalar or array property with samples.
 *  A sample is the bytes of its values; an array sample also has its dimensions. This is plain data for the writer: the
 *  fields are public.
 */
class CTestAbcProperty
{
    public:

    enum EKind
    {
        KIND_COMPOUND = 0,
        KIND_SCALAR   = 1,
        KIND_ARRAY    = 2
    };

    /** The types of values, numbered as the Alembic files number them */
    enum EPod
    {
        POD_BOOLEAN = 0,
        POD_UINT8,
        POD_INT8,
        POD_UINT16,
        POD_INT16,
        POD_UINT32,
        POD_INT32,
        POD_UINT64,
        POD_INT64,
        POD_FLOAT16,
        POD_FLOAT32,
        POD_FLOAT64,
        POD_STRING,
        POD_WSTRING
    };

    GUCEF::CORE::CString name;
    EKind kind;
    EPod pod;
    GUCEF::UInt32 extent;
    GUCEF::UInt32 timeSampling;
    GUCEF::CORE::CString metaData;
    GUCEF::vector< GUCEF::vector< GUCEF::UInt8 > > samples;
    GUCEF::vector< GUCEF::vector< GUCEF::UInt64 > > dimensions;
    GUCEF::vector< CTestAbcProperty > children;

    CTestAbcProperty( void );

    CTestAbcProperty( const GUCEF::CORE::CString& name, EKind kind, EPod pod, GUCEF::UInt32 extent, GUCEF::UInt32 timeSampling, const GUCEF::CORE::CString& metaData = GUCEF::CORE::CString::Empty );

    static CTestAbcProperty Compound( const GUCEF::CORE::CString& name, const GUCEF::CORE::CString& metaData = GUCEF::CORE::CString::Empty );

    static CTestAbcProperty Scalar( const GUCEF::CORE::CString& name, EPod pod, GUCEF::UInt32 extent, GUCEF::UInt32 timeSampling = 0, const GUCEF::CORE::CString& metaData = GUCEF::CORE::CString::Empty );

    static CTestAbcProperty Array( const GUCEF::CORE::CString& name, EPod pod, GUCEF::UInt32 extent, GUCEF::UInt32 timeSampling = 0, const GUCEF::CORE::CString& metaData = GUCEF::CORE::CString::Empty );

    /** Adds a sample of numbers of the type of values of the property: the numbers are converted and appended; an array sample gets the dimension count / extent */
    CTestAbcProperty& AddNumbers( const GUCEF::vector< GUCEF::Float64 >& numbers );

    CTestAbcProperty& AddNumber( GUCEF::Float64 number );

    /** Adds a sample of the bytes as they are, with count / extent as the array dimension */
    CTestAbcProperty& AddRaw( const GUCEF::vector< GUCEF::UInt8 >& bytes, GUCEF::UInt64 count );

    /** Adds a sample of strings, each ended by a zero byte */
    CTestAbcProperty& AddStrings( const GUCEF::CORE::CString::StringVector& strings );

    CTestAbcProperty& AddChild( const CTestAbcProperty& child );

    /** The number of bytes of one value of the type */
    static GUCEF::UInt32 GetPodSize( EPod pod );
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_ABC_TESTAPP_TESTABCPROPERTY_H ? */
