/*
 *  assetpluginUNREAL: Joins the landscape sections of the packages of one landscape into a terrain of the intermediate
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
#include <string.h>

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEASSEMBLER_H
#include "assetpluginUNREAL_CUnrealLandscapeAssembler.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEASSEMBLER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEASSEMBLER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#include "assetpluginUNREAL_CUnrealExportPropertyCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPNGWRITER_H
#include "assetpluginUNREAL_CUnrealPngWriter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPNGWRITER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPNGWRITER_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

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

const char* const SourceName = "unreal";

/** A name that is safe as part of a file name */
CORE::CString
SafeName( const CORE::CString& text )
{GUCEF_TRACE;

    const char* source = text.C_String();
    const UInt32 byteCount = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    CORE::CString out;
    for ( UInt32 i=0; i<byteCount; ++i )
    {
        const char c = source[ i ];
        const bool ok = ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) || '-' == c || '_' == c;
        out += ok ? c : '_';
    }
    return out.IsNULLOrEmpty() ? CORE::CString( "landscape" ) : out;
}

/** The object name of an object path: after the last '.', else after the last '/' */
CORE::CString
ObjectNameOf( const CORE::CString& path )
{GUCEF_TRACE;

    const char* text = path.C_String();
    const Int32 byteCount = path.ByteSize() > 0 ? (Int32) path.ByteSize() - 1 : 0;
    Int32 at = byteCount - 1;
    while ( at >= 0 && '.' != text[ at ] )
        --at;
    if ( at < 0 )
    {
        at = byteCount - 1;
        while ( at >= 0 && '/' != text[ at ] )
            --at;
    }
    return at < 0 ? path : CORE::CString( text + at + 1 );
}

CORE::CString
WithoutLayerInfoSuffix( const CORE::CString& name )
{GUCEF_TRACE;

    static const char* const suffix = "_LayerInfo";
    const UInt32 length = (UInt32) strlen( suffix );
    const UInt32 byteCount = name.ByteSize() > 0 ? name.ByteSize() - 1 : 0;
    if ( byteCount > length && 0 == memcmp( name.C_String() + ( byteCount - length ), suffix, length ) )
        return name.SubstrFromRange( 0, name.Length() - length );
    return name;
}

/** Rotates the vector by the quaternion (x, y, z, w) */
void
Rotate( const Float64 q[ 4 ], const Float64 v[ 3 ], Float64 out[ 3 ] )
{GUCEF_TRACE;

    // v' = v + 2w (q x v) + 2 q x (q x v)
    const Float64 cx = q[ 1 ] * v[ 2 ] - q[ 2 ] * v[ 1 ];
    const Float64 cy = q[ 2 ] * v[ 0 ] - q[ 0 ] * v[ 2 ];
    const Float64 cz = q[ 0 ] * v[ 1 ] - q[ 1 ] * v[ 0 ];
    out[ 0 ] = v[ 0 ] + 2.0 * ( q[ 3 ] * cx + q[ 1 ] * cz - q[ 2 ] * cy );
    out[ 1 ] = v[ 1 ] + 2.0 * ( q[ 3 ] * cy + q[ 2 ] * cx - q[ 0 ] * cz );
    out[ 2 ] = v[ 2 ] + 2.0 * ( q[ 3 ] * cz + q[ 0 ] * cy - q[ 1 ] * cx );
}

struct SLayerOut
{
    CORE::CString path;
    CORE::CString name;
    bool noWeightBlend;
    CORE::CString physicalMaterial;
    GUCEF::vector< UInt8 > weights;
    bool any;

    SLayerOut( void ) : path(), name(), noWeightBlend( false ), physicalMaterial(), weights(), any( false ) {}
};

/** Name and flags of a layer: from its layer info package when the resolver finds it, else from the object path */
void
ResolveLayer( const CUnrealObjectPathResolver& resolver, SLayerOut& layer )
{GUCEF_TRACE;

    layer.name = WithoutLayerInfoSuffix( ObjectNameOf( layer.path ) );
    CORE::CString vfsPath;
    if ( !resolver.Resolve( layer.path, vfsPath ) )
        return;
    CUnrealPackage package;
    if ( !package.Open( vfsPath ) )
        return;
    const CUnrealPackage::TExportVector& exports = package.GetExports();
    for ( size_t e=0; e<exports.size(); ++e )
    {
        if ( package.GetClassName( exports[ e ] ) != "LandscapeLayerInfoObject" )
            continue;
        CUnrealExportPropertyCache cache;
        const CORE::CDataNode* node = cache.Get( package, (Int32) e );
        if ( GUCEF_NULL == node )
            return;
        const CUnrealObjectProperties p( *node );
        const CORE::CString layerName = p.GetString( "LayerName" );
        if ( !layerName.IsNULLOrEmpty() && layerName != "None" )
            layer.name = layerName;
        else
            layer.name = WithoutLayerInfoSuffix( exports[ e ].objectName );
        layer.noWeightBlend = p.GetBool( "bNoWeightBlend", false );
        layer.physicalMaterial = p.GetString( "PhysMaterial" );
        return;
    }
}

bool
StoreBuffer( const CORE::CString& path, const CORE::CDynamicBuffer& buffer )
{GUCEF_TRACE;

    return VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( path, buffer, 0, true );
}

bool
StorePng( const CORE::CString& path, const GUCEF::vector< UInt8 >& grey, UInt32 columns, UInt32 rows )
{GUCEF_TRACE;

    CORE::CDynamicBuffer png;
    return CUnrealPngWriter::Write( &grey[ 0 ], columns, rows, 1, 8, png ) && StoreBuffer( path, png );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CUnrealLandscapeAssembler::IsVisibilityLayer( const CORE::CString& layerInfoPath )
{GUCEF_TRACE;

    return layerInfoPath.HasSubstr( "DataLayer" ) >= 0 || layerInfoPath.HasSubstr( "__LANDSCAPE_VISIBILITY__" ) >= 0;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealLandscapeAssembler::Assemble( const GUCEF::vector< CUnrealLandscapeSection >& sections ,
                                     const CUnrealObjectPathResolver& resolver                ,
                                     const CORE::CString& folder                              ,
                                     ASSETCONVERTER::CAssetTerrain& terrain                   ,
                                     Float64 nodeTranslation[ 3 ]                             ,
                                     Float64 nodeQuat[ 4 ]                                    ,
                                     ASSETCONVERTER::CConversionReport& report                ,
                                     TLayerWeightVector* layerWeights                         )
{GUCEF_TRACE;

    if ( GUCEF_NULL != layerWeights )
        layerWeights->clear();

    // the root: the Landscape itself when there is one, else the first proxy; every proxy of a landscape has the same origin
    const CUnrealLandscapeSection* root = GUCEF_NULL;
    Int32 minX = 0, minY = 0, maxX = 0, maxY = 0;
    UInt32 componentCount = 0;
    UInt32 componentQuads = 0;
    for ( size_t s=0; s<sections.size(); ++s )
    {
        if ( GUCEF_NULL == root || ( !sections[ s ].isProxy && root->isProxy ) )
            root = &sections[ s ];
        for ( size_t c=0; c<sections[ s ].components.size(); ++c )
        {
            const CUnrealLandscapeSection::SComponent& component = sections[ s ].components[ c ];
            const Int32 size = (Int32) component.componentSizeQuads;
            if ( 0 == componentCount )
            {
                minX = component.sectionBaseX; minY = component.sectionBaseY;
                maxX = component.sectionBaseX + size; maxY = component.sectionBaseY + size;
                componentQuads = component.componentSizeQuads;
            }
            else
            {
                if ( component.sectionBaseX < minX ) minX = component.sectionBaseX;
                if ( component.sectionBaseY < minY ) minY = component.sectionBaseY;
                if ( component.sectionBaseX + size > maxX ) maxX = component.sectionBaseX + size;
                if ( component.sectionBaseY + size > maxY ) maxY = component.sectionBaseY + size;
            }
            ++componentCount;
        }
    }
    if ( GUCEF_NULL == root || 0 == componentCount )
    {
        report.AddError( SourceName, sections.empty() ? CORE::CString::Empty : sections[ 0 ].actorName, "the landscape has no component that could be read" );
        return false;
    }
    const CORE::CString name = SafeName( root->actorName );
    const UInt32 columns = (UInt32) ( maxX - minX ) + 1;
    const UInt32 rows = (UInt32) ( maxY - minY ) + 1;
    if ( (UInt64) columns * rows > 0x20000000ULL )
    {
        report.AddError( SourceName, name, "the landscape grid of " + CORE::UInt32ToString( columns ) + " x " + CORE::UInt32ToString( rows ) + " vertices is too large" );
        return false;
    }
    const size_t vertexCount = (size_t) columns * rows;

    GUCEF::vector< UInt16 > heights( vertexCount, 0 );
    GUCEF::vector< bool > present( vertexCount, false );
    GUCEF::vector< SLayerOut > layers;
    GUCEF::vector< UInt8 > visibility;
    UInt32 emptyLayerInfos = 0;

    for ( size_t s=0; s<sections.size(); ++s )
    {
        for ( size_t n=0; n<sections[ s ].notes.size(); ++n )
            report.AddApproximation( SourceName, sections[ s ].actorName, sections[ s ].notes[ n ] );
        for ( size_t c=0; c<sections[ s ].components.size(); ++c )
        {
            const CUnrealLandscapeSection::SComponent& component = sections[ s ].components[ c ];
            const UInt32 side = component.componentSizeQuads + 1;
            const UInt32 x0 = (UInt32) ( component.sectionBaseX - minX );
            const UInt32 y0 = (UInt32) ( component.sectionBaseY - minY );
            if ( component.heights.size() != (size_t) side * side )
                continue;
            for ( UInt32 qy=0; qy<side; ++qy )
            {
                for ( UInt32 qx=0; qx<side; ++qx )
                {
                    const size_t at = (size_t) ( y0 + qy ) * columns + x0 + qx;
                    if ( !present[ at ] )
                    {
                        present[ at ] = true;
                        heights[ at ] = component.heights[ (size_t) qy * side + qx ];
                    }
                }
            }
            for ( size_t l=0; l<component.layers.size(); ++l )
            {
                const CUnrealLandscapeSection::SLayerWeights& weights = component.layers[ l ];
                if ( weights.weights.size() != (size_t) side * side )
                    continue;
                if ( weights.layerInfoPath.IsNULLOrEmpty() )
                {
                    ++emptyLayerInfos;
                    continue;
                }
                const bool isVisibility = IsVisibilityLayer( weights.layerInfoPath );
                GUCEF::vector< UInt8 >* target = GUCEF_NULL;
                if ( isVisibility )
                {
                    if ( visibility.empty() )
                        visibility.assign( vertexCount, 0 );
                    target = &visibility;
                }
                else
                {
                    size_t index = 0;
                    while ( index < layers.size() && layers[ index ].path != weights.layerInfoPath )
                        ++index;
                    if ( index == layers.size() )
                    {
                        SLayerOut layer;
                        layer.path = weights.layerInfoPath;
                        layer.weights.assign( vertexCount, 0 );
                        layers.push_back( layer );
                    }
                    target = &layers[ index ].weights;
                    layers[ index ].any = true;
                }
                // a vertex shared by components keeps the weight of the component that set its height
                for ( UInt32 qy=0; qy<side; ++qy )
                    for ( UInt32 qx=0; qx<side; ++qx )
                    {
                        const size_t at = (size_t) ( y0 + qy ) * columns + x0 + qx;
                        const UInt8 value = weights.weights[ (size_t) qy * side + qx ];
                        if ( value > (*target)[ at ] )
                            (*target)[ at ] = value;
                    }
            }
        }
    }
    if ( emptyLayerInfos > 0 )
        report.AddApproximation( SourceName, name, CORE::UInt32ToString( emptyLayerInfos ) + " layer allocations name no layer info: their weights are left out" );

    // the cells that no component covers: component sized blocks whose centre vertex has no height
    UInt32 missingCells = 0;
    UInt32 missingVertices = 0;
    for ( size_t i=0; i<vertexCount; ++i )
        if ( !present[ i ] )
            ++missingVertices;
    if ( missingVertices > 0 && componentQuads > 0 )
    {
        for ( UInt32 cy=0; cy*componentQuads<rows-1; ++cy )
            for ( UInt32 cx=0; cx*componentQuads<columns-1; ++cx )
            {
                const UInt32 mx = cx * componentQuads + componentQuads / 2;
                const UInt32 my = cy * componentQuads + componentQuads / 2;
                if ( mx < columns && my < rows && !present[ (size_t) my * columns + mx ] )
                    ++missingCells;
            }
    }

    // fill: the nearest present vertex of the row, else the nearest row that has one
    GUCEF::vector< UInt16 > filled = heights;
    GUCEF::vector< bool > rowHasData( rows, false );
    for ( UInt32 y=0; y<rows; ++y )
        for ( UInt32 x=0; x<columns && !rowHasData[ y ]; ++x )
            rowHasData[ y ] = present[ (size_t) y * columns + x ];
    for ( UInt32 y=0; y<rows; ++y )
    {
        if ( !rowHasData[ y ] )
            continue;
        UInt32 left = 0;
        bool haveLeft = false;
        GUCEF::vector< Int32 > nextPresent( columns, -1 );
        Int32 next = -1;
        for ( Int32 x=(Int32) columns-1; x>=0; --x )
        {
            if ( present[ (size_t) y * columns + (UInt32) x ] )
                next = x;
            nextPresent[ (size_t) x ] = next;
        }
        for ( UInt32 x=0; x<columns; ++x )
        {
            if ( present[ (size_t) y * columns + x ] )
            {
                left = x;
                haveLeft = true;
                continue;
            }
            const Int32 right = nextPresent[ x ];
            Int32 source = -1;
            if ( haveLeft && ( right < 0 || x - left <= (UInt32) right - x ) )
                source = (Int32) left;
            else
                source = right;
            if ( source >= 0 )
                filled[ (size_t) y * columns + x ] = heights[ (size_t) y * columns + (UInt32) source ];
        }
    }
    for ( UInt32 y=0; y<rows; ++y )
    {
        if ( rowHasData[ y ] )
            continue;
        Int32 best = -1;
        for ( UInt32 distance=1; distance<rows && best < 0; ++distance )
        {
            if ( y >= distance && rowHasData[ y - distance ] ) best = (Int32) ( y - distance );
            else if ( y + distance < rows && rowHasData[ y + distance ] ) best = (Int32) ( y + distance );
        }
        if ( best >= 0 )
            for ( UInt32 x=0; x<columns; ++x )
                filled[ (size_t) y * columns + x ] = filled[ (size_t) best * columns + x ];
    }
    if ( missingVertices > 0 )
        report.AddApproximation( SourceName, name, CORE::UInt32ToString( missingCells ) + " component cells are missing (" + CORE::UInt32ToString( missingVertices ) +
                                 " vertices): filled flat from their neighbours and marked as holes" );

    // the files
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    vfs.CreateDir( folder );
    const CORE::CString prefix = ASSETCONVERTER::CVfsPaths::Join( folder, name );
    ASSETCONVERTER::CAssetTerrain result;
    result.name = root->actorName;
    result.columns = columns;
    result.rows = rows;
    result.heightFile = prefix + "_height.r16";
    if ( !ASSETCONVERTER::CAssetTerrain::WriteHeights( result.heightFile, filled ) )
    {
        report.AddError( SourceName, name, "the height file " + result.heightFile + " cannot be written" );
        return false;
    }
    report.AddOutputFile( result.heightFile, CORE::CString::StringVector() );

    const Float64 scaleZ = root->rootScale[ 2 ];
    result.heightScale = (Float32) ( scaleZ / 128.0 );
    result.heightBias = (Float32) ( -32768.0 * scaleZ / 128.0 );
    result.spacing[ 0 ] = (Float32) root->rootScale[ 0 ];
    result.spacing[ 1 ] = (Float32) root->rootScale[ 1 ];

    GUCEF::vector< UInt8 > holes;
    if ( !visibility.empty() || missingVertices > 0 )
    {
        holes = visibility.empty() ? GUCEF::vector< UInt8 >( vertexCount, 0 ) : visibility;
        for ( size_t i=0; i<vertexCount; ++i )
            if ( !present[ i ] )
                holes[ i ] = 255;
        bool any = false;
        for ( size_t i=0; i<vertexCount && !any; ++i )
            any = holes[ i ] > 127;
        if ( any )
        {
            const CORE::CString path = prefix + "_holes.png";
            if ( !StorePng( path, holes, columns, rows ) )
            {
                report.AddError( SourceName, name, "the holes picture " + path + " cannot be written" );
                return false;
            }
            report.AddOutputFile( path, CORE::CString::StringVector() );
            result.holes.m_name = name + "_holes";
            result.holes.m_sources.push_back( path );
            result.holes.m_usage = ASSETCONVERTER::TEXTUREUSAGE_MASK;
        }
    }

    for ( size_t l=0; l<layers.size(); ++l )
    {
        SLayerOut& layer = layers[ l ];
        bool any = false;
        for ( size_t i=0; i<vertexCount && !any; ++i )
            any = 0 != layer.weights[ i ];
        ResolveLayer( resolver, layer );
        if ( !any )
        {
            report.AddInfo( SourceName, name, "the layer " + layer.name + " has no weight anywhere: it is left out" );
            continue;
        }
        // the weight of a missing cell is none
        for ( size_t i=0; i<vertexCount; ++i )
            if ( !present[ i ] )
                layer.weights[ i ] = 0;
        const CORE::CString path = prefix + "_" + SafeName( layer.name ) + "_weight.png";
        if ( !StorePng( path, layer.weights, columns, rows ) )
        {
            report.AddError( SourceName, name, "the weight picture " + path + " cannot be written" );
            return false;
        }
        report.AddOutputFile( path, CORE::CString::StringVector() );
        ASSETCONVERTER::CAssetTerrainLayer out;
        out.name = layer.name;
        out.noWeightBlend = layer.noWeightBlend;
        out.weights.m_name = name + "_" + layer.name + "_weight";
        out.weights.m_sources.push_back( path );
        out.weights.m_usage = ASSETCONVERTER::TEXTUREUSAGE_MASK;
        out.extras.SetAttribute( "layerInfo", layer.path );
        if ( !layer.physicalMaterial.IsNULLOrEmpty() && layer.physicalMaterial != "None" )
            out.extras.SetAttribute( "physicalMaterial", layer.physicalMaterial );
        result.layers.push_back( out );
        if ( GUCEF_NULL != layerWeights )
            layerWeights->push_back( layer.weights );
    }

    // source facts
    result.extras.SetAttribute( "landscapeGuid", root->landscapeGuid );
    result.extras.SetAttribute( "componentSizeQuads", componentQuads );
    result.extras.SetAttribute( "components", componentCount );
    result.extras.SetAttribute( "missingComponents", missingCells );
    result.extras.SetAttribute( "sections", (UInt32) sections.size() );
    result.extras.SetAttribute( "material", root->materialPath );
    result.extras.SetAttribute( "editLayers", root->editLayerCount );
    result.extras.SetAttribute( "sectionBaseX", (Int32) minX );
    result.extras.SetAttribute( "sectionBaseY", (Int32) minY );
    terrain = result;

    // the node: the root location plus the root rotation of the scaled smallest section base
    const Float64 base[ 3 ] = { root->rootScale[ 0 ] * minX, root->rootScale[ 1 ] * minY, 0.0 };
    Float64 rotated[ 3 ];
    Rotate( root->rootRotation, base, rotated );
    for ( UInt32 i=0; i<3; ++i )
        nodeTranslation[ i ] = root->rootLocation[ i ] + rotated[ i ];
    for ( UInt32 i=0; i<4; ++i )
        nodeQuat[ i ] = root->rootRotation[ i ];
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
