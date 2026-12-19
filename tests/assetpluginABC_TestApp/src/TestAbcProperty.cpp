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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>
#include "TestAbcProperty.h"
/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

CTestAbcProperty::CTestAbcProperty( void )
    : name()
    , kind( KIND_COMPOUND )
    , pod( POD_FLOAT64 )
    , extent( 1 )
    , timeSampling( 0 )
    , metaData()
    , samples()
    , dimensions()
    , children()
{
}

/*-------------------------------------------------------------------------*/

CTestAbcProperty::CTestAbcProperty( const CORE::CString& propertyName, EKind propertyKind, EPod propertyPod, UInt32 propertyExtent, UInt32 propertyTimeSampling, const CORE::CString& propertyMetaData )
    : name( propertyName )
    , kind( propertyKind )
    , pod( propertyPod )
    , extent( propertyExtent )
    , timeSampling( propertyTimeSampling )
    , metaData( propertyMetaData )
    , samples()
    , dimensions()
    , children()
{
}

/*-------------------------------------------------------------------------*/

CTestAbcProperty
CTestAbcProperty::Compound( const CORE::CString& name, const CORE::CString& metaData )
{
    return CTestAbcProperty( name, KIND_COMPOUND, POD_FLOAT64, 1, 0, metaData );
}

/*-------------------------------------------------------------------------*/

CTestAbcProperty
CTestAbcProperty::Scalar( const CORE::CString& name, EPod pod, UInt32 extent, UInt32 timeSampling, const CORE::CString& metaData )
{
    return CTestAbcProperty( name, KIND_SCALAR, pod, extent, timeSampling, metaData );
}

/*-------------------------------------------------------------------------*/

CTestAbcProperty
CTestAbcProperty::Array( const CORE::CString& name, EPod pod, UInt32 extent, UInt32 timeSampling, const CORE::CString& metaData )
{
    return CTestAbcProperty( name, KIND_ARRAY, pod, extent, timeSampling, metaData );
}

/*-------------------------------------------------------------------------*/

UInt32
CTestAbcProperty::GetPodSize( EPod pod )
{
    switch ( pod )
    {
        case POD_BOOLEAN : case POD_UINT8 : case POD_INT8 : return 1;
        case POD_UINT16 : case POD_INT16 : case POD_FLOAT16 : return 2;
        case POD_UINT32 : case POD_INT32 : case POD_FLOAT32 : return 4;
        default : return 8;
    }
}

/*-------------------------------------------------------------------------*/

CTestAbcProperty&
CTestAbcProperty::AddNumbers( const vector< Float64 >& numbers )
{
    const UInt32 size = GetPodSize( pod );
    vector< UInt8 > bytes( numbers.size() * size );
    for ( size_t n=0; n<numbers.size(); ++n )
    {
        UInt8* item = &bytes[ n * size ];
        const Float64 number = numbers[ n ];
        switch ( pod )
        {
            case POD_BOOLEAN : item[ 0 ] = 0.0 != number ? 1 : 0; break;
            case POD_UINT8   : item[ 0 ] = (UInt8) number; break;
            case POD_INT8    : { Int8 v = (Int8) number; memcpy( item, &v, 1 ); break; }
            case POD_UINT16  : { UInt16 v = (UInt16) number; memcpy( item, &v, 2 ); break; }
            case POD_INT16   : { Int16 v = (Int16) number; memcpy( item, &v, 2 ); break; }
            case POD_UINT32  : { UInt32 v = (UInt32) number; memcpy( item, &v, 4 ); break; }
            case POD_INT32   : { Int32 v = (Int32) number; memcpy( item, &v, 4 ); break; }
            case POD_UINT64  : { UInt64 v = (UInt64) number; memcpy( item, &v, 8 ); break; }
            case POD_INT64   : { Int64 v = (Int64) number; memcpy( item, &v, 8 ); break; }
            case POD_FLOAT16 : { UInt16 v = (UInt16) number; memcpy( item, &v, 2 ); break; }   // the bits of the half float
            case POD_FLOAT32 : { Float32 v = (Float32) number; memcpy( item, &v, 4 ); break; }
            default          : { memcpy( item, &number, 8 ); break; }
        }
    }
    return AddRaw( bytes, numbers.size() );
}

/*-------------------------------------------------------------------------*/

CTestAbcProperty&
CTestAbcProperty::AddNumber( Float64 number )
{
    vector< Float64 > numbers;
    numbers.push_back( number );
    return AddNumbers( numbers );
}

/*-------------------------------------------------------------------------*/

CTestAbcProperty&
CTestAbcProperty::AddRaw( const vector< UInt8 >& bytes, UInt64 count )
{
    samples.push_back( bytes );
    vector< UInt64 > sampleDimensions;
    sampleDimensions.push_back( extent > 0 ? count / extent : count );
    dimensions.push_back( sampleDimensions );
    return *this;
}

/*-------------------------------------------------------------------------*/

CTestAbcProperty&
CTestAbcProperty::AddStrings( const CORE::CString::StringVector& strings )
{
    vector< UInt8 > bytes;
    for ( size_t s=0; s<strings.size(); ++s )
    {
        const UInt32 length = strings[ s ].ByteSize() > 0 ? strings[ s ].ByteSize() - 1 : 0;
        for ( UInt32 c=0; c<length; ++c )
            bytes.push_back( (UInt8) strings[ s ].C_String()[ c ] );
        bytes.push_back( 0 );
    }
    return AddRaw( bytes, strings.size() * extent );
}

/*-------------------------------------------------------------------------*/

CTestAbcProperty&
CTestAbcProperty::AddChild( const CTestAbcProperty& child )
{
    children.push_back( child );
    return *this;
}

/*-------------------------------------------------------------------------*/
