/*
 *  AssetConverterLib: a physical material, the contact properties of a surface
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

#include "AssetConverterLib_CAssetPhysicalMaterial.h"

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

CAssetPhysicalMaterial::CAssetPhysicalMaterial( void )
    : name()
    , source()
    , staticFriction( 0.7f )
    , dynamicFriction( 0.7f )
    , restitution( 0.3f )
    , density( 1000.0f )
    , frictionCombine( "average" )
    , restitutionCombine( "average" )
    , surfaceType()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetPhysicalMaterial::IsCombineMode( const CORE::CString& mode )
{GUCEF_TRACE;

    return "average" == mode || "minimum" == mode || "multiply" == mode || "maximum" == mode;
}

/*-------------------------------------------------------------------------*/

bool
CAssetPhysicalMaterial::IsValid( CORE::CString& problem ) const
{GUCEF_TRACE;

    if ( !IsCombineMode( frictionCombine ) )
    {
        problem = "the friction combine mode '" + frictionCombine + "' is not known";
        return false;
    }
    if ( !IsCombineMode( restitutionCombine ) )
    {
        problem = "the restitution combine mode '" + restitutionCombine + "' is not known";
        return false;
    }
    if ( !( staticFriction >= 0.0f ) || !( dynamicFriction >= 0.0f ) )
    {
        problem = "a friction is negative";
        return false;
    }
    if ( !( restitution >= 0.0f ) )
    {
        problem = "the restitution is negative";
        return false;
    }
    if ( !( density >= 0.0f ) )
    {
        problem = "the density is negative";
        return false;
    }
    problem.Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetPhysicalMaterial::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "format", "gupphysmat" );
    node.SetAttribute( "version", (UInt32) 1 );
    node.SetAttribute( "name", name );
    node.SetAttribute( "source", source );
    node.SetAttribute( "staticFriction", staticFriction );
    node.SetAttribute( "dynamicFriction", dynamicFriction );
    node.SetAttribute( "restitution", restitution );
    node.SetAttribute( "density", density );
    node.SetAttribute( "frictionCombine", frictionCombine );
    node.SetAttribute( "restitutionCombine", restitutionCombine );
    node.SetAttribute( "surfaceType", surfaceType );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetPhysicalMaterial::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    const CAssetPhysicalMaterial d;
    typedef CAssetValueCodec C;
    *this = d;
    name = C::ReadString( node, "name", d.name );
    source = C::ReadString( node, "source", d.source );
    staticFriction = C::ReadFloat( node, "staticFriction", d.staticFriction );
    dynamicFriction = C::ReadFloat( node, "dynamicFriction", d.dynamicFriction );
    restitution = C::ReadFloat( node, "restitution", d.restitution );
    density = C::ReadFloat( node, "density", d.density );
    frictionCombine = C::ReadString( node, "frictionCombine", d.frictionCombine );
    restitutionCombine = C::ReadString( node, "restitutionCombine", d.restitutionCombine );
    surfaceType = C::ReadString( node, "surfaceType", d.surfaceType );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetPhysicalMaterial::HasSameValues( const CAssetPhysicalMaterial& other ) const
{GUCEF_TRACE;

    return staticFriction == other.staticFriction && dynamicFriction == other.dynamicFriction && restitution == other.restitution &&
           density == other.density && frictionCombine == other.frictionCombine && restitutionCombine == other.restitutionCombine &&
           surfaceType == other.surfaceType;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
