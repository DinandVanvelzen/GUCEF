/*
 *  gucefMATERIAL: a collection of material parameters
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

#include "gucefMATERIAL_CMaterialParameterCollection.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MATERIAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMaterialParameterCollection::SVector::SVector( void )
{GUCEF_TRACE;

    value[ 0 ] = value[ 1 ] = value[ 2 ] = value[ 3 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CMaterialParameterCollection::SVector::SVector( Float32 x, Float32 y, Float32 z, Float32 w )
{GUCEF_TRACE;

    value[ 0 ] = x; value[ 1 ] = y; value[ 2 ] = z; value[ 3 ] = w;
}

/*-------------------------------------------------------------------------*/

CMaterialParameterCollection::CMaterialParameterCollection( void )
    : name()
    , scalars()
    , vectors()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CMaterialParameterCollection::GetScalar( const CORE::CString& parameterName, Float32& value ) const
{GUCEF_TRACE;

    TScalarMap::const_iterator i = scalars.find( parameterName );
    if ( i == scalars.end() )
        return false;
    value = (*i).second;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialParameterCollection::GetVector( const CORE::CString& parameterName, Float32 value[ 4 ] ) const
{GUCEF_TRACE;

    TVectorMap::const_iterator i = vectors.find( parameterName );
    if ( i == vectors.end() )
        return false;
    for ( UInt32 c=0; c<4; ++c )
        value[ c ] = (*i).second.value[ c ];
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMaterialParameterCollection::SetScalar( const CORE::CString& parameterName, Float32 value )
{GUCEF_TRACE;

    scalars[ parameterName ] = value;
}

/*-------------------------------------------------------------------------*/

void
CMaterialParameterCollection::SetVector( const CORE::CString& parameterName, const Float32 value[ 4 ] )
{GUCEF_TRACE;

    vectors[ parameterName ] = SVector( value[ 0 ], value[ 1 ], value[ 2 ], value[ 3 ] );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialParameterCollection::IsValid( CORE::CString& problem ) const
{GUCEF_TRACE;

    TScalarMap::const_iterator s = scalars.begin();
    while ( s != scalars.end() )
    {
        if ( vectors.find( (*s).first ) != vectors.end() )
        {
            problem = "'" + (*s).first + "' is both a scalar and a vector";
            return false;
        }
        ++s;
    }
    problem.Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialParameterCollection::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "format", "gupmpc" );
    node.SetAttribute( "version", (UInt32) 1 );
    node.SetAttribute( "name", name );
    CORE::CDataNode* scalarNode = node.AddChild( "scalars", GUCEF_DATATYPE_OBJECT );
    TScalarMap::const_iterator s = scalars.begin();
    while ( s != scalars.end() )
    {
        scalarNode->SetAttribute( (*s).first, (*s).second );
        ++s;
    }
    CORE::CDataNode* vectorNode = node.AddChild( "vectors", GUCEF_DATATYPE_OBJECT );
    TVectorMap::const_iterator v = vectors.begin();
    while ( v != vectors.end() )
    {
        CORE::CDataNode::TVariantVector list;
        for ( UInt32 c=0; c<4; ++c )
            list.push_back( CORE::CVariant( (*v).second.value[ c ] ) );
        vectorNode->SetValuesOfChildByName( (*v).first, list );
        ++v;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialParameterCollection::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    *this = CMaterialParameterCollection();
    const CORE::CVariant nameValue = node.GetAttributeValueOrChildValueByName( "name" );
    name = nameValue.IsNULLOrEmpty() ? CORE::CString::Empty : nameValue.AsString();
    const CORE::CDataNode* scalarNode = node.FindChild( "scalars" );
    if ( GUCEF_NULL != scalarNode )
        for ( UInt32 a=0; a<scalarNode->GetAttCount(); ++a )
        {
            const CORE::CDataNode::TKeyValuePair* attribute = scalarNode->GetAttribute( a );
            if ( GUCEF_NULL != attribute )
                scalars[ attribute->first ] = attribute->second.AsFloat32( 0.0f );
        }
    const CORE::CDataNode* vectorNode = node.FindChild( "vectors" );
    if ( GUCEF_NULL != vectorNode )
        for ( const CORE::CDataNode* entry = vectorNode->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            CORE::CDataNode::TVariantVector values;
            vectors[ entry->GetName() ] = SVector();
            if ( vectorNode->GetValuesOfChildByName( entry->GetName(), values ) )
                for ( UInt32 c=0; c<4 && c<values.size(); ++c )
                    vectors[ entry->GetName() ].value[ c ] = values[ c ].AsFloat32( 0.0f );
        }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MATERIAL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
