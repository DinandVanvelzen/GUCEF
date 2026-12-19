/*
 *  the baked lighting of a scene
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

#ifndef ASSETCONVERTERLIB_CASSETVALUECODEC_H
#include "AssetConverterLib_CAssetValueCodec.h"
#define ASSETCONVERTERLIB_CASSETVALUECODEC_H
#endif /* ASSETCONVERTERLIB_CASSETVALUECODEC_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "AssetConverterLib_CAssetBakedLighting.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

template< typename T >
bool
SerializeList( CORE::CDataNode& node, const char* name, const GUCEF::vector< T >& items )
{
    if ( items.empty() )
        return true;
    CORE::CDataNode* list = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == list )
        return false;
    bool ok = true;
    for ( size_t i=0; i<items.size(); ++i )
        if ( !items[ i ].Serialize( *list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) ) )
            ok = false;
    return ok;
}

template< typename T >
bool
DeserializeList( const CORE::CDataNode& node, const char* name, GUCEF::vector< T >& items )
{
    items.clear();
    const CORE::CDataNode* list = node.FindChild( name );
    if ( GUCEF_NULL == list )
        return true;
    bool ok = true;
    for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        T item;
        if ( !item.Deserialize( *entry ) )
            ok = false;
        items.push_back( item );
    }
    return ok;
}

}


/*-------------------------------------------------------------------------*/

CAssetBakedLighting::CAssetBakedLighting( void )
    : source()
    , pages()
    , bindings()
    , reflectionProbes()
    , probeFields()
    , reflectionIntensity( 1.0f )
    , notConverted( "notConverted", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetBakedLighting::IsEmpty( void ) const
{GUCEF_TRACE;

    return source.IsNULLOrEmpty() && pages.empty() && bindings.empty() && reflectionProbes.empty() && probeFields.empty() &&
           1.0f == reflectionIntensity && !notConverted.HasChildren() && 0 == notConverted.GetAttCount();
}

/*-------------------------------------------------------------------------*/

bool
CAssetBakedLighting::IsValid( CORE::CString& problem, UInt32 nodeCount ) const
{GUCEF_TRACE;

    for ( size_t b=0; b<bindings.size(); ++b )
    {
        const CAssetLightmapBinding& binding = bindings[ b ];
        CORE::CString reason;
        if ( !binding.IsValid( reason ) )
        {
            problem = "binding " + CORE::UInt32ToString( (UInt32) b ) + ": " + reason;
            return false;
        }
        if ( binding.page >= (Int32) pages.size() || binding.shadowPage >= (Int32) pages.size() )
        {
            problem = "binding " + CORE::UInt32ToString( (UInt32) b ) + " names a page that does not exist";
            return false;
        }
        if ( nodeCount > 0 && binding.node >= (Int32) nodeCount )
        {
            problem = "binding " + CORE::UInt32ToString( (UInt32) b ) + " names a node that does not exist";
            return false;
        }
    }
    for ( size_t f=0; f<probeFields.size(); ++f )
    {
        CORE::CString reason;
        if ( !probeFields[ f ].IsValid( reason ) )
        {
            problem = "probe field " + CORE::UInt32ToString( (UInt32) f ) + ": " + reason;
            return false;
        }
    }
    if ( nodeCount > 0 )
    {
        for ( size_t r=0; r<reflectionProbes.size(); ++r )
        {
            if ( reflectionProbes[ r ].node < 0 || reflectionProbes[ r ].node >= (Int32) nodeCount )
            {
                problem = "reflection probe " + CORE::UInt32ToString( (UInt32) r ) + " names a node that does not exist";
                return false;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetBakedLighting::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "source", source );
    CAssetValueCodec::WriteFloat( node, "reflectionIntensity", reflectionIntensity, 1.0f );
    bool ok = SerializeList( node, "pages", pages );
    ok = SerializeList( node, "bindings", bindings ) && ok;
    ok = SerializeList( node, "reflectionProbes", reflectionProbes ) && ok;
    ok = SerializeList( node, "probeFields", probeFields ) && ok;
    if ( notConverted.HasChildren() || notConverted.GetAttCount() > 0 )
    {
        CORE::CDataNode* copy = node.AddChild( notConverted );
        if ( GUCEF_NULL != copy )
            copy->SetName( "notConverted" );
        else
            ok = false;
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CAssetBakedLighting::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    *this = CAssetBakedLighting();
    source = CAssetValueCodec::ReadString( node, "source", CORE::CString::Empty );
    reflectionIntensity = CAssetValueCodec::ReadFloat( node, "reflectionIntensity", 1.0f );
    bool ok = DeserializeList( node, "pages", pages );
    ok = DeserializeList( node, "bindings", bindings ) && ok;
    ok = DeserializeList( node, "reflectionProbes", reflectionProbes ) && ok;
    ok = DeserializeList( node, "probeFields", probeFields ) && ok;
    const CORE::CDataNode* extra = node.FindChild( "notConverted" );
    if ( GUCEF_NULL != extra )
    {
        notConverted = *extra;
        notConverted.SetName( "notConverted" );
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

void
CAssetBakedLighting::ScaleDistances( Float32 scale )
{GUCEF_TRACE;

    for ( size_t r=0; r<reflectionProbes.size(); ++r )
        reflectionProbes[ r ].ScaleDistances( scale );
    for ( size_t f=0; f<probeFields.size(); ++f )
        probeFields[ f ].ScaleDistances( scale );
}

/*-------------------------------------------------------------------------*/

void
CAssetBakedLighting::ConvertSpace( const Float32 p[ 9 ], Float32 scale )
{GUCEF_TRACE;

    for ( size_t r=0; r<reflectionProbes.size(); ++r )
        reflectionProbes[ r ].ConvertSpace( p, scale );
    for ( size_t f=0; f<probeFields.size(); ++f )
        probeFields[ f ].ConvertSpace( p, scale );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
