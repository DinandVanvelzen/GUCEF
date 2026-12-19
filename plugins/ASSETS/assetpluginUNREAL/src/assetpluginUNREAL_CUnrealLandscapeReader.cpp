/*
 *  assetpluginUNREAL: Reads the landscape actors of an editor package: components, heightmaps and weightmaps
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

#include <math.h>

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEREADER_H
#include "assetpluginUNREAL_CUnrealLandscapeReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#include "assetpluginUNREAL_CUnrealExportPropertyCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H
#include "assetpluginUNREAL_CUnrealTransformMath.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H
#include "assetpluginUNREAL_CUnrealPackageIndex.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECONVERTER_H
#include "assetpluginUNREAL_CUnrealTextureConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTEXTURECONVERTER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** A decoded texture: 8 bit samples, rows from the top */
struct SDecoded
{
    UInt32 width;
    UInt32 height;
    UInt32 channels;
    GUCEF::vector< UInt8 > pixels;
    bool failed;
    CORE::CString reason;

    SDecoded( void ) : width( 0 ), height( 0 ), channels( 0 ), pixels(), failed( false ), reason() {}

    /** Sample 'channel' (0 red .. 3 alpha) of a texel; a grey texture gives its value for every channel, a missing alpha is opaque */
    UInt8 Sample( UInt32 x, UInt32 y, UInt32 channel ) const
    {
        const size_t texel = (size_t) y * width + x;
        if ( 1 == channels )
            return pixels[ texel ];
        if ( channel >= channels )
            return 3 == channel ? 255 : 0;
        return pixels[ texel * channels + channel ];
    }
};

typedef GUCEF::map< Int32, SDecoded > TDecodedMap;

/** The export index an object reference of the properties names, -1 for none, an import or an index outside the table */
Int32
ReferencedExport( const CUnrealPackage& package, const CUnrealObjectProperties& p, const CORE::CString& path )
{GUCEF_TRACE;

    if ( !p.Has( path ) )
        return -1;
    const Int32 value = p.GetInt32( path, 0 );
    if ( value <= 0 )
        return -1;
    const CUnrealPackageIndex index( value );
    if ( !index.IsExport() || index.ToExportIndex() >= package.GetExports().size() )
        return -1;
    return (Int32) index.ToExportIndex();
}

/** The block offset (texels) of a ScaleBias vector: round( Z * size ) for the heightmap, the half texel corrected for the weightmaps */
UInt32
BlockOffset( Float64 bias, UInt32 size, bool halfTexel )
{GUCEF_TRACE;

    Float64 texels = bias * (Float64) size;
    if ( halfTexel )
        texels = texels < 1.0 ? 0.0 : texels - 0.5;
    return texels <= 0.0 ? 0 : (UInt32) floor( texels + 0.5 );
}

/** The texel of a block that holds the vertex at component-local quad 'q' (see the class description) */
UInt32
BlockTexel( UInt32 q, UInt32 subsectionQuads, UInt32 numSubsections )
{GUCEF_TRACE;

    UInt32 section = 0;
    if ( q > 0 )
    {
        section = ( q - 1 ) / subsectionQuads;
        if ( section > numSubsections - 1 )
            section = numSubsections - 1;
    }
    return section * ( subsectionQuads + 1 ) + ( q - section * subsectionQuads );
}

/** Decodes a texture export once; the entry says why it failed. False only when the provider is missing or the read was cancelled. */
bool
Decode( CUnrealPackage& package, Int32 exportIndex, CIUnrealOodleProvider* provider, const ASSETCONVERTER::CConversionReport* cancellation, TDecodedMap& cache, const SDecoded*& out, CORE::CString& fatal )
{GUCEF_TRACE;

    out = GUCEF_NULL;
    TDecodedMap::iterator found = cache.find( exportIndex );
    if ( found == cache.end() )
    {
        SDecoded decoded;
        CUnrealTextureConverter::SResult result;
        if ( !CUnrealTextureConverter::ConvertWithPixels( package, (UInt32) exportIndex, provider, cancellation, CORE::CString::Empty, result, decoded.pixels ) )
        {
            if ( result.providerMissing || result.cancelled )
            {
                fatal = result.error.IsNULLOrEmpty() ? CORE::CString( "the texture read was cancelled" ) : result.error;
                return false;
            }
            decoded.failed = true;
            decoded.reason = result.error;
        }
        else
        {
            decoded.width = result.width;
            decoded.height = result.height;
            decoded.channels = result.channels;
            if ( decoded.channels < 1 || decoded.channels > 4 || decoded.pixels.size() < (size_t) decoded.width * decoded.height * decoded.channels )
            {
                decoded.failed = true;
                decoded.reason = "the texture has no 8 bit pixels (" + result.sourceFormat + ")";
            }
        }
        found = cache.insert( TDecodedMap::value_type( exportIndex, decoded ) ).first;
    }
    out = &found->second;
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealLandscapeReader::CUnrealLandscapeReader( void )
    : m_error()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnrealLandscapeReader::IsLandscapeActorClass( const CORE::CString& className )
{GUCEF_TRACE;

    return className == "Landscape" || className == "LandscapeStreamingProxy" || className == "LandscapeProxy";
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealLandscapeReader::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealLandscapeReader::Read( CUnrealPackage& package                                ,
                              UInt32 actorExport                                     ,
                              CIUnrealOodleProvider* provider                        ,
                              const ASSETCONVERTER::CConversionReport* cancellation  ,
                              CUnrealLandscapeSection& out                           )
{GUCEF_TRACE;

    m_error = CORE::CString::Empty;
    out.Clear();
    const CUnrealPackage::TExportVector& exports = package.GetExports();
    if ( actorExport >= exports.size() )
    {
        m_error = "The export " + CORE::UInt32ToString( actorExport ) + " is not in the package";
        return false;
    }
    const CORE::CString className = package.GetClassName( exports[ actorExport ] );
    if ( !IsLandscapeActorClass( className ) )
    {
        m_error = "The export " + exports[ actorExport ].objectName + " is of the class " + className + ", not a landscape actor";
        return false;
    }

    CUnrealExportPropertyCache cache;
    const CORE::CDataNode* actorRoot = cache.Get( package, (Int32) actorExport );
    if ( GUCEF_NULL == actorRoot )
    {
        m_error = "The properties of " + exports[ actorExport ].objectName + " cannot be read: " + cache.GetError();
        return false;
    }
    const CUnrealObjectProperties actor( *actorRoot );

    out.actorName = exports[ actorExport ].objectName;
    out.isProxy = className != "Landscape";
    out.landscapeGuid = actor.GetString( "LandscapeGuid" );
    out.materialPath = actor.GetString( "LandscapeMaterial" );
    out.castShadows = actor.GetBool( "CastShadow", true ) && actor.GetBool( "bCastDynamicShadow", true );
    out.lod0ScreenSize = (Float32) actor.GetDouble( "LOD0ScreenSize", 0.0 );
    out.lod0Distribution = (Float32) actor.GetDouble( "LOD0DistributionSetting", 0.0 );
    out.lodDistribution = (Float32) actor.GetDouble( "LODDistributionSetting", 0.0 );
    out.sectionOffset[ 0 ] = (Int32) actor.GetComponent( "LandscapeSectionOffset", "x", 0.0 );
    out.sectionOffset[ 1 ] = (Int32) actor.GetComponent( "LandscapeSectionOffset", "y", 0.0 );
    const UInt32 virtualTextureCount = actor.GetCount( "RuntimeVirtualTextures" );
    for ( UInt32 v=0; v<virtualTextureCount; ++v )
    {
        const CORE::CString path = actor.GetString( "RuntimeVirtualTextures/" + CORE::UInt32ToString( v ) );
        if ( !path.IsNULLOrEmpty() && "None" != path )
            out.runtimeVirtualTextures.push_back( path );
    }
    out.editLayerCount = actor.GetCount( "LandscapeEditLayers" ) + actor.GetCount( "LandscapeLayers" );
    if ( out.editLayerCount > 0 )
        out.notes.push_back( "The landscape has " + CORE::UInt32ToString( out.editLayerCount ) + " edit layers: the stored result of the layers is read, the layers are not composited" );

    // the root component: the landscape origin
    const Int32 rootExport = ReferencedExport( package, actor, "RootComponent" );
    if ( rootExport >= 0 )
    {
        const CORE::CDataNode* rootNode = cache.Get( package, rootExport );
        if ( GUCEF_NULL != rootNode )
        {
            const CUnrealObjectProperties root( *rootNode );
            const Float64 unitScale[ 3 ] = { 1.0, 1.0, 1.0 };
            CUnrealTransformMath::ReadVector( root, "RelativeLocation", out.rootLocation, GUCEF_NULL );
            CUnrealTransformMath::ReadRotatorAsQuat( root, "RelativeRotation", out.rootRotation );
            CUnrealTransformMath::ReadVector( root, "RelativeScale3D", out.rootScale, unitScale );
        }
        else
            out.notes.push_back( "The root component of " + out.actorName + " cannot be read: the landscape sits at the origin" );
    }

    // the components: the array of the actor, else the LandscapeComponent exports below it
    GUCEF::vector< UInt32 > componentExports;
    const UInt32 listed = actor.GetCount( "LandscapeComponents" );
    for ( UInt32 i=0; i<listed; ++i )
    {
        const Int32 index = ReferencedExport( package, actor, "LandscapeComponents/" + CORE::UInt32ToString( i ) );
        if ( index >= 0 )
            componentExports.push_back( (UInt32) index );
        else
            out.notes.push_back( "Component " + CORE::UInt32ToString( i ) + " of the actor is not an object of this package: it is left out" );
    }
    if ( 0 == listed )
    {
        for ( size_t e=0; e<exports.size(); ++e )
            if ( exports[ e ].outerIndex.IsExport() && exports[ e ].outerIndex.ToExportIndex() == actorExport && package.GetClassName( exports[ e ] ) == "LandscapeComponent" )
                componentExports.push_back( (UInt32) e );
    }

    TDecodedMap textures;
    for ( size_t c=0; c<componentExports.size(); ++c )
    {
        const CORE::CString label = "Component " + exports[ componentExports[ c ] ].objectName;
        const CORE::CDataNode* node = cache.Get( package, (Int32) componentExports[ c ] );
        if ( GUCEF_NULL == node )
        {
            out.notes.push_back( label + ": its properties cannot be read, it is left out" );
            continue;
        }
        const CUnrealObjectProperties p( *node );

        CUnrealLandscapeSection::SComponent component;
        component.sectionBaseX = p.GetInt32( "SectionBaseX", 0 );
        component.sectionBaseY = p.GetInt32( "SectionBaseY", 0 );
        component.componentSizeQuads = (UInt32) p.GetInt32( "ComponentSizeQuads", actor.GetInt32( "ComponentSizeQuads", 0 ) );
        component.subsectionSizeQuads = (UInt32) p.GetInt32( "SubsectionSizeQuads", actor.GetInt32( "SubsectionSizeQuads", 0 ) );
        component.numSubsections = (UInt32) p.GetInt32( "NumSubsections", actor.GetInt32( "NumSubsections", 1 ) );
        component.hasOverrideMaterial = p.Has( "OverrideMaterial" ) && p.GetInt32( "OverrideMaterial", 0 ) != 0;
        const UInt32 S = component.subsectionSizeQuads;
        const UInt32 N = component.numSubsections;
        const UInt32 C = component.componentSizeQuads;
        if ( 0 == S || 0 == N || 0 == C || C != S * N )
        {
            out.notes.push_back( label + ": the sizes " + CORE::UInt32ToString( C ) + " / " + CORE::UInt32ToString( S ) + " / " + CORE::UInt32ToString( N ) + " do not describe a component, it is left out" );
            continue;
        }
        const UInt32 block = ( S + 1 ) * N;

        // the heights
        const Int32 heightExport = ReferencedExport( package, p, "HeightmapTexture" );
        if ( heightExport < 0 )
        {
            out.notes.push_back( label + ": its heightmap is not a texture of this package, it is left out" );
            continue;
        }
        const SDecoded* heightmap = GUCEF_NULL;
        if ( !Decode( package, heightExport, provider, cancellation, textures, heightmap, m_error ) )
            return false;
        const UInt32 offsetX = BlockOffset( p.GetComponent( "HeightmapScaleBias", "z", 0.0 ), heightmap->width, false );
        const UInt32 offsetY = BlockOffset( p.GetComponent( "HeightmapScaleBias", "w", 0.0 ), heightmap->height, false );
        if ( heightmap->failed || offsetX + block > heightmap->width || offsetY + block > heightmap->height )
        {
            out.notes.push_back( label + ": " + ( heightmap->failed ? "its heightmap cannot be decoded (" + heightmap->reason + ")" : CORE::CString( "its block lies outside its heightmap" ) ) + ", it is left out" );
            continue;
        }
        component.heights.resize( (size_t) ( C + 1 ) * ( C + 1 ) );
        for ( UInt32 qy=0; qy<=C; ++qy )
        {
            const UInt32 ty = offsetY + BlockTexel( qy, S, N );
            for ( UInt32 qx=0; qx<=C; ++qx )
            {
                const UInt32 tx = offsetX + BlockTexel( qx, S, N );
                component.heights[ (size_t) qy * ( C + 1 ) + qx ] = (UInt16) ( ( (UInt32) heightmap->Sample( tx, ty, 0 ) << 8 ) | heightmap->Sample( tx, ty, 1 ) );
            }
        }

        // the weights of the allocated layers
        const UInt32 allocations = p.GetCount( "WeightmapLayerAllocations" );
        for ( UInt32 a=0; a<allocations; ++a )
        {
            const CORE::CString base = "WeightmapLayerAllocations/" + CORE::UInt32ToString( a );
            const UInt32 textureSlot = (UInt32) p.GetInt32( base + "/WeightmapTextureIndex", 0 );
            const UInt32 channel = (UInt32) p.GetInt32( base + "/WeightmapTextureChannel", 0 );
            CUnrealLandscapeSection::SLayerWeights layer;
            layer.layerInfoPath = p.GetString( base + "/LayerInfo" );
            const CORE::CString layerLabel = label + " layer " + ( layer.layerInfoPath.IsNULLOrEmpty() ? CORE::CString( "#" ) + CORE::UInt32ToString( a ) : layer.layerInfoPath );
            const Int32 weightExport = textureSlot < p.GetCount( "WeightmapTextures" ) ? ReferencedExport( package, p, "WeightmapTextures/" + CORE::UInt32ToString( textureSlot ) ) : -1;
            if ( weightExport < 0 || channel > 3 )
            {
                out.notes.push_back( layerLabel + ": its weightmap is not a texture of this package or its channel is not valid, the layer is left out" );
                continue;
            }
            const SDecoded* weightmap = GUCEF_NULL;
            if ( !Decode( package, weightExport, provider, cancellation, textures, weightmap, m_error ) )
                return false;
            const UInt32 weightX = BlockOffset( p.GetComponent( "WeightmapScaleBias", "z", 0.0 ), weightmap->width, true );
            const UInt32 weightY = BlockOffset( p.GetComponent( "WeightmapScaleBias", "w", 0.0 ), weightmap->height, true );
            if ( weightmap->failed || weightX + block > weightmap->width || weightY + block > weightmap->height )
            {
                out.notes.push_back( layerLabel + ": " + ( weightmap->failed ? "its weightmap cannot be decoded (" + weightmap->reason + ")" : CORE::CString( "its block lies outside its weightmap" ) ) + ", the layer is left out" );
                continue;
            }
            layer.weights.resize( (size_t) ( C + 1 ) * ( C + 1 ) );
            for ( UInt32 qy=0; qy<=C; ++qy )
            {
                const UInt32 ty = weightY + BlockTexel( qy, S, N );
                for ( UInt32 qx=0; qx<=C; ++qx )
                    layer.weights[ (size_t) qy * ( C + 1 ) + qx ] = weightmap->Sample( weightX + BlockTexel( qx, S, N ), ty, channel );
            }
            component.layers.push_back( layer );
        }
        out.components.push_back( component );
    }

    if ( out.components.empty() )
        out.notes.push_back( "The actor " + out.actorName + " holds no component that could be read" );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
