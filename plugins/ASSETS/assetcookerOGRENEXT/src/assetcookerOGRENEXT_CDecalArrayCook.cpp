/*
 *  assetcookerOGRENEXT: the array textures and the values of the decals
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
#include <algorithm>
#include <iterator>

#include "OgreDataStream.h"
#include "OgreException.h"
#include "OgreImage2.h"
#include "OgreTextureBox.h"

#ifndef GUCEF_IMAGE_CPIXELMAPCHANNELACCESS_H
#include "gucefIMAGE_CPixelMapChannelAccess.h"
#define GUCEF_IMAGE_CPIXELMAPCHANNELACCESS_H
#endif /* GUCEF_IMAGE_CPIXELMAPCHANNELACCESS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREBAKER_H
#include "AssetConverterLib_CTextureBaker.h"
#define ASSETCONVERTERLIB_CTEXTUREBAKER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREBAKER_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTURECOOKER_H
#include "AssetConverterLib_CTextureCooker.h"
#define ASSETCONVERTERLIB_CTEXTURECOOKER_H
#endif /* ASSETCONVERTERLIB_CTEXTURECOOKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALGRAPHCOOK_H
#include "assetcookerOGRECOMMON_CMaterialGraphCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALGRAPHCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALGRAPHCOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLAN_H
#include "assetcookerOGRENEXT_CMaterialPlan.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLAN_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMATERIALPLAN_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#include "assetcookerOGRENEXT_COgreNextCooker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H ? */

#include "assetcookerOGRENEXT_CDecalArrayCook.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

/** The names of the files and the pixel formats */
static const char* const ArrayNames[ CDecalArrayCook::ARRAY_COUNT ] = { "decalcolours", "decalnormals", "decalemission" };

/** The samples along a side of a texel of a slice: a larger picture is read with gaps */
static const UInt32 MaxSamples = 16;

/** The roughness and metalness of decals are read at this many points along a side of the texture */
static const UInt32 SurfaceSamples = 32;

/** The slice of a graph has at least this many texels along a side: noise and shapes have no size of their own */
static const UInt32 GraphSliceSize = 256;

/*-------------------------------------------------------------------------*/

static UInt32
WrapTexel( Int32 texel, UInt32 size, IMAGE::TWrapMode mode )
{GUCEF_TRACE;

    const Int32 count = (Int32) size;
    if ( IMAGE::WRAPMODE_CLAMP == mode )
        return (UInt32) std::min( std::max( texel, (Int32) 0 ), count - 1 );
    const Int32 period = IMAGE::WRAPMODE_MIRROR == mode ? count * 2 : count;
    Int32 wrapped = texel % period;
    if ( wrapped < 0 )
        wrapped += period;
    return (UInt32) ( wrapped < count ? wrapped : period - 1 - wrapped );
}

/*-------------------------------------------------------------------------*/

static Float32
Limit( Float32 value, Float32 lowest, Float32 highest )
{GUCEF_TRACE;

    return value > lowest ? std::min( value, highest ) : lowest;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDecalArrayCook::CPlacement::CPlacement( void )
    : m_isPlaced( false )
    , m_order( 0 )
    , m_roughness( 1.0f )
    , m_metalness( 0.0f )
    , m_ignoresAlphaDiffuse( false )
    , m_changes( 0 )
    , m_multiplies( false )
{GUCEF_TRACE;

    for ( UInt32 k=0; k<ARRAY_COUNT; ++k )
        m_slices[ k ] = 0;
}

/*-------------------------------------------------------------------------*/

bool
CDecalArrayCook::CPlacement::IsPlaced( void ) const
{GUCEF_TRACE;

    return m_isPlaced;
}

/*-------------------------------------------------------------------------*/

UInt32
CDecalArrayCook::CPlacement::GetSlice( EArray kind ) const
{GUCEF_TRACE;

    return m_slices[ kind ];
}

/*-------------------------------------------------------------------------*/

UInt32
CDecalArrayCook::CPlacement::GetOrder( void ) const
{GUCEF_TRACE;

    return m_order;
}

/*-------------------------------------------------------------------------*/

Float32
CDecalArrayCook::CPlacement::GetRoughness( void ) const
{GUCEF_TRACE;

    return m_roughness;
}

/*-------------------------------------------------------------------------*/

Float32
CDecalArrayCook::CPlacement::GetMetalness( void ) const
{GUCEF_TRACE;

    return m_metalness;
}

/*-------------------------------------------------------------------------*/

bool
CDecalArrayCook::CPlacement::IgnoresAlphaDiffuse( void ) const
{GUCEF_TRACE;

    return m_ignoresAlphaDiffuse;
}

/*-------------------------------------------------------------------------*/

UInt32
CDecalArrayCook::CPlacement::GetChanges( void ) const
{GUCEF_TRACE;

    return m_changes;
}

/*-------------------------------------------------------------------------*/

bool
CDecalArrayCook::CPlacement::Multiplies( void ) const
{GUCEF_TRACE;

    return m_multiplies;
}

/*-------------------------------------------------------------------------*/

CDecalArrayCook::SPicture::SPicture( void )
    : width( 0 )
    , height( 0 )
    , texels()
{GUCEF_TRACE;

    wrap[ 0 ] = wrap[ 1 ] = IMAGE::WRAPMODE_REPEAT;
}

/*-------------------------------------------------------------------------*/

CDecalArrayCook::SSlice::SSlice( void )
    : material( -1 )
    , graph( -1 )
    , isWeighted( false )
    , opacity( 1.0f )
{GUCEF_TRACE;

    uvScale[ 0 ] = uvScale[ 1 ] = 1.0f;
    uvOffset[ 0 ] = uvOffset[ 1 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
CDecalArrayCook::SSlice::operator==( const SSlice& other ) const
{GUCEF_TRACE;

    return material == other.material && graph == other.graph && isWeighted == other.isWeighted && opacity == other.opacity &&
           uvScale[ 0 ] == other.uvScale[ 0 ] && uvScale[ 1 ] == other.uvScale[ 1 ] &&
           uvOffset[ 0 ] == other.uvOffset[ 0 ] && uvOffset[ 1 ] == other.uvOffset[ 1 ];
}

/*-------------------------------------------------------------------------*/

CDecalArrayCook::SSource::SSource( void )
    : picture( GUCEF_NULL )
    , transform()
{GUCEF_TRACE;

    wrap[ 0 ] = wrap[ 1 ] = IMAGE::WRAPMODE_REPEAT;
}

/*-------------------------------------------------------------------------*/

void
CDecalArrayCook::SSource::Sample( Float32 u, Float32 v, Float32 rgba[ 4 ] ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == picture )
    {
        rgba[ 0 ] = rgba[ 1 ] = rgba[ 2 ] = rgba[ 3 ] = 1.0f;
        return;
    }
    const MATH::TFloat32Point2D place = transform.TransformPoint2D( MATH::TFloat32Point2D( u, v ) );
    const Float32 x = place.x * picture->width - 0.5f;
    const Float32 y = place.y * picture->height - 0.5f;
    const Int32 left = (Int32) floorf( x );
    const Int32 top = (Int32) floorf( y );
    const Float32 along = x - left;
    const Float32 down = y - top;
    const size_t columns[ 2 ] = { WrapTexel( left, picture->width, wrap[ 0 ] ), WrapTexel( left + 1, picture->width, wrap[ 0 ] ) };
    const size_t rows[ 2 ] = { WrapTexel( top, picture->height, wrap[ 1 ] ), WrapTexel( top + 1, picture->height, wrap[ 1 ] ) };
    for ( UInt32 c=0; c<4; ++c )
    {
        const Float32 upper = picture->texels[ ( rows[ 0 ] * picture->width + columns[ 0 ] ) * 4 + c ] * ( 1.0f - along ) + picture->texels[ ( rows[ 0 ] * picture->width + columns[ 1 ] ) * 4 + c ] * along;
        const Float32 lower = picture->texels[ ( rows[ 1 ] * picture->width + columns[ 0 ] ) * 4 + c ] * ( 1.0f - along ) + picture->texels[ ( rows[ 1 ] * picture->width + columns[ 1 ] ) * 4 + c ] * along;
        rgba[ c ] = upper * ( 1.0f - down ) + lower * down;
    }
}

/*-------------------------------------------------------------------------*/

CDecalArrayCook::CDecalArrayCook( const ASSETCONVERTER::CAssetScene& scene    ,
                                  OGRECOMMON::COutputNames& names             ,
                                  const ASSETCONVERTER::CCookProfile& profile ,
                                  ASSETCONVERTER::CConversionReport& report   )
    : m_scene( scene )
    , m_names( names )
    , m_profile( profile )
    , m_report( report )
    , m_placements()
    , m_graphs()
    , m_pictures()
{GUCEF_TRACE;

    for ( UInt32 k=0; k<ARRAY_COUNT; ++k )
        m_isUsed[ k ] = false;
}

/*-------------------------------------------------------------------------*/

CDecalArrayCook::~CDecalArrayCook()
{GUCEF_TRACE;

    DeleteGraphs();
}

/*-------------------------------------------------------------------------*/

CDecalArrayCook::CGraphSampler::CGraphSampler( void )
    : sources()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CDecalArrayCook::CGraphSampler::Sample( const CORE::CString& texture, const Float32* uvw, UInt32 dims, Float32 rgba[ 4 ] )
{GUCEF_TRACE;

    GUCEF::map< CORE::CString, SSource >::const_iterator source = sources.find( texture );
    if ( 2 != dims || source == sources.end() )
        return false;
    (*source).second.Sample( uvw[ 0 ], uvw[ 1 ], rgba );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDecalArrayCook::CGraphSampler::GetSize( const CORE::CString& texture, UInt32 size[ 3 ] )
{GUCEF_TRACE;

    GUCEF::map< CORE::CString, SSource >::const_iterator source = sources.find( texture );
    if ( source == sources.end() )
        return false;
    size[ 0 ] = (*source).second.picture->width;
    size[ 1 ] = (*source).second.picture->height;
    size[ 2 ] = 1;
    return true;
}

/*-------------------------------------------------------------------------*/

CDecalArrayCook::CGraphOfDecal::CGraphOfDecal( void )
    : sampler()
    , graph( sampler )
    , material( -1 )
{GUCEF_TRACE;

    uvScale[ 0 ] = uvScale[ 1 ] = 1.0f;
    uvOffset[ 0 ] = uvOffset[ 1 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

void
CDecalArrayCook::DeleteGraphs( void )
{GUCEF_TRACE;

    for ( size_t g=0; g<m_graphs.size(); ++g )
        GUCEF_DELETE m_graphs[ g ];
    m_graphs.clear();
}

/*-------------------------------------------------------------------------*/

Int32
CDecalArrayCook::AddGraph( UInt32 node, const ASSETCONVERTER::CAssetDecal& source, const CORE::CString& subject, bool isFirstNode )
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetMaterial& material = m_scene.m_materials[ source.material ];
    const CORE::CDataNode* extension = material.m_extensions.FindChild( "GUCEF_material_graph" );
    if ( GUCEF_NULL == extension )
        return -1;
    const CORE::CString& sourceName = COgreNextCooker::TargetName;
    ASSETCONVERTER::CAssetMaterialGraph graph;
    CORE::CString problem;
    CGraphOfDecal* entry = GUCEF_NEW CGraphOfDecal();
    if ( !OGRECOMMON::CMaterialGraphCook::LoadGraph( m_scene, *extension, graph, problem ) || !entry->graph.Create( graph, problem ) )
    {
        GUCEF_DELETE entry;
        m_report.AddApproximation( sourceName, subject, "the graph of the material is not run for the decal, the plain values of the material are used: " + problem );
        return -1;
    }

    // the same picture as that of another decal
    for ( size_t g=0; g<m_graphs.size() && !entry->graph.DependsOnPlace(); ++g )
    {
        const CGraphOfDecal& other = *m_graphs[ g ];
        if ( other.material == source.material && other.uvScale[ 0 ] == source.uvScale[ 0 ] && other.uvScale[ 1 ] == source.uvScale[ 1 ] &&
             other.uvOffset[ 0 ] == source.uvOffset[ 0 ] && other.uvOffset[ 1 ] == source.uvOffset[ 1 ] )
        {
            GUCEF_DELETE entry;
            return (Int32) g;
        }
    }
    entry->material = source.material;
    for ( UInt32 c=0; c<2; ++c )
    {
        entry->uvScale[ c ] = source.uvScale[ c ];
        entry->uvOffset[ c ] = source.uvOffset[ c ];
    }
    entry->graph.SetPlace( source, m_scene, node );

    // the textures by the names of the graph
    const CORE::CDataNode* bindings = extension->FindChild( "textureBindings" );
    for ( const CORE::CDataNode* b = GUCEF_NULL != bindings ? bindings->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != b; b = b->GetNext() )
    {
        const CORE::CString name = b->GetAttributeValueOrChildValueByName( "name" ).AsString();
        const CORE::CDataNode* description = GUCEF_NULL;
        for ( const CORE::CDataNode* t = graph.textures.GetFirstChild(); GUCEF_NULL != t && GUCEF_NULL == description; t = t->GetNext() )
            if ( t->GetAttributeValueOrChildValueByName( "name" ).AsString() == name )
                description = t;
        if ( GUCEF_NULL == description || "2d" != graph.GetTextureKind( name ) )
            continue;
        ASSETCONVERTER::CAssetTextureReference reference;
        reference.textureIndex = b->GetAttributeValueOrChildValueByName( "texture" ).AsInt32( -1 );
        SSource picture;
        if ( !GetSource( reference, description->GetAttributeValueOrChildValueByName( "srgb" ).AsBool( false ), SSlice(), picture ) )
            continue;
        // the sampler of the graph wins over the one of the texture
        CORE::CString::StringVector address;
        description->GetValuesOfChildByName( "address", address );
        for ( size_t a=0; a<2 && 2 == address.size(); ++a )
            picture.wrap[ a ] = "clamp" == address[ a ] ? IMAGE::WRAPMODE_CLAMP : ( "mirror" == address[ a ] ? IMAGE::WRAPMODE_MIRROR : IMAGE::WRAPMODE_REPEAT );
        entry->sampler.sources[ name ] = picture;
    }

    const CORE::CDataNode* parameters = extension->FindChild( "parameters" );
    for ( const CORE::CDataNode* p = GUCEF_NULL != parameters ? parameters->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != p; p = p->GetNext() )
    {
        CORE::CDataNode::TVariantVector values;
        parameters->GetValuesOfChildByName( p->GetName(), values );
        Float32 numbers[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        if ( values.empty() || values.size() > 4 || values.size() != graph.GetParameterWidth( p->GetName() ) )
        {
            if ( isFirstNode )
                m_report.AddApproximation( sourceName, subject, "the value of the parameter " + p->GetName() + " does not fit the graph of the material: it is left out" );
            continue;
        }
        for ( size_t v=0; v<values.size(); ++v )
            numbers[ v ] = values[ v ].AsFloat32();
        entry->graph.SetParameter( p->GetName(), numbers, (UInt32) values.size() );
    }
    UInt32 index = 0;
    for ( const CORE::CDataNode* c = graph.collections.GetFirstChild(); GUCEF_NULL != c; c = c->GetNext(), ++index )
        for ( size_t k=0; k<m_scene.m_parameterCollections.size(); ++k )
        {
            const ASSETCONVERTER::CAssetParameterCollection& collection = m_scene.m_parameterCollections[ k ];
            const CORE::CString parameter = c->GetAttributeValueOrChildValueByName( "parameter" ).AsString();
            Float32 numbers[ 4 ];
            if ( collection.name != c->GetAttributeValueOrChildValueByName( "collection" ).AsString() )
                continue;
            if ( collection.GetVector( parameter, numbers ) )
                entry->graph.SetCollectionValue( index, numbers, 4 );
            else
            if ( collection.GetScalar( parameter, numbers[ 0 ] ) )
                entry->graph.SetCollectionValue( index, numbers, 1 );
        }

    if ( isFirstNode && !entry->graph.GetFixedInputs().empty() )
        m_report.AddApproximation( sourceName, subject, "the picture of the decal is made from the graph of its material when it is cooked, with one value of: " + CORE::StringVectorToString( entry->graph.GetFixedInputs() ) );
    m_graphs.push_back( entry );
    return (Int32) m_graphs.size() - 1;
}

/*-------------------------------------------------------------------------*/

const CDecalArrayCook::CPlacement*
CDecalArrayCook::GetPlacement( size_t decal, UInt32 node ) const
{GUCEF_TRACE;

    GUCEF::map< UInt32, CPlacement >::const_iterator own = m_nodePlacements.find( node );
    if ( own != m_nodePlacements.end() )
        return (*own).second.m_isPlaced ? &(*own).second : GUCEF_NULL;
    return decal < m_placements.size() && m_placements[ decal ].m_isPlaced ? &m_placements[ decal ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDecalArrayCook::GetFile( EArray kind ) const
{GUCEF_TRACE;

    return m_files[ kind ];
}

/*-------------------------------------------------------------------------*/

void
CDecalArrayCook::GetFiles( CORE::CString::StringVector& files ) const
{GUCEF_TRACE;

    files.clear();
    for ( UInt32 k=0; k<ARRAY_COUNT; ++k )
        if ( !m_files[ k ].IsNULLOrEmpty() )
            files.push_back( m_files[ k ] );
}

/*-------------------------------------------------------------------------*/

UInt32
CDecalArrayCook::GetAffects( const ASSETCONVERTER::CAssetDecal& decal, const ASSETCONVERTER::CAssetMaterial& material )
{GUCEF_TRACE;

    return ASSETCONVERTER::CAssetMaterial::DECALBLEND_EMISSIVE == material.m_decalBlend ? (UInt32) ASSETCONVERTER::CAssetDecal::AFFECTS_EMISSIVE : decal.affects;
}

/*-------------------------------------------------------------------------*/

const CDecalArrayCook::SPicture*
CDecalArrayCook::GetPicture( const ASSETCONVERTER::CAssetTextureReference& reference, bool isColour )
{GUCEF_TRACE;

    if ( !CMaterialPlan::IsPicture( m_scene, reference ) )
        return GUCEF_NULL;
    const CORE::CString key = ( isColour ? "colour" : "data" ) + CORE::Int32ToString( reference.textureIndex );
    TPictureMap::const_iterator known = m_pictures.find( key );
    if ( known != m_pictures.end() )
        return (*known).second.width > 0 ? &(*known).second : GUCEF_NULL;

    SPicture& picture = m_pictures[ key ];
    const ASSETCONVERTER::CAssetTexture& texture = m_scene.m_textures[ reference.textureIndex ];
    IMAGE::TPixelMapPtr pixels;
    CORE::CString name, problem;
    if ( !ASSETCONVERTER::CTextureBaker::BakePicture( texture, pixels, name, problem ) || pixels.IsNULL() )
    {
        m_report.AddError( COgreNextCooker::TargetName, texture.m_name, "the texture of a decal cannot be read: " + problem );
        return GUCEF_NULL;
    }
    if ( sizeof( UInt8 ) != pixels->GetPixelChannelSize() || 0 == pixels->GetWidthInPixels() || 0 == pixels->GetHeightInPixels() )
    {
        m_report.AddError( COgreNextCooker::TargetName, texture.m_name, "the texture of a decal does not have channels of 8 bits" );
        return GUCEF_NULL;
    }
    Float32 linear[ 256 ];
    for ( UInt32 value=0; value<256; ++value )
        linear[ value ] = isColour ? IMAGE::CPixelMapChannelAccess::SrgbToLinear( value / 255.0f ) : value / 255.0f;
    const UInt32 channels = pixels->GetNumberOfChannelsPerPixel();
    const UInt8* source = static_cast< const UInt8* >( pixels->GetDataPtr() );
    const size_t count = (size_t) pixels->GetWidthInPixels() * pixels->GetHeightInPixels();
    picture.texels.resize( count * 4 );
    for ( size_t t=0; t<count; ++t )
    {
        const UInt8* in = source + t * channels;
        for ( UInt32 c=0; c<3; ++c )
            picture.texels[ t * 4 + c ] = linear[ in[ channels >= 3 ? c : 0 ] ];
        picture.texels[ t * 4 + 3 ] = 4 == channels ? in[ 3 ] / 255.0f : 1.0f;
    }
    picture.width = pixels->GetWidthInPixels();
    picture.height = pixels->GetHeightInPixels();
    picture.wrap[ 0 ] = texture.m_wrapS;
    picture.wrap[ 1 ] = texture.m_wrapT;
    return &picture;
}

/*-------------------------------------------------------------------------*/

bool
CDecalArrayCook::GetSource( const ASSETCONVERTER::CAssetTextureReference& reference, bool isColour, const SSlice& slice, SSource& source )
{GUCEF_TRACE;

    source.picture = GetPicture( reference, isColour );
    for ( UInt32 c=0; c<2 && GUCEF_NULL != source.picture; ++c )
        source.wrap[ c ] = source.picture->wrap[ c ];
    source.transform = CMaterialPlan::GetUvTransform( reference ) *
                       MATH::TFloat32Matrix3D::Translation2D( MATH::TFloat32Vector2D( slice.uvOffset[ 0 ], slice.uvOffset[ 1 ] ) ) *
                       MATH::TFloat32Matrix3D::Scale2D( MATH::TFloat32Vector2D( slice.uvScale[ 0 ], slice.uvScale[ 1 ] ) );
    return GUCEF_NULL != source.picture;
}

/*-------------------------------------------------------------------------*/

const ASSETCONVERTER::CAssetTextureReference&
CDecalArrayCook::GetReference( const ASSETCONVERTER::CAssetMaterial& material, EArray kind )
{GUCEF_TRACE;

    return ARRAY_COLOUR == kind ? material.m_baseColorTexture : ( ARRAY_NORMAL == kind ? material.m_normalTexture : material.m_emissiveTexture );
}

/*-------------------------------------------------------------------------*/

UInt32
CDecalArrayCook::AddSlice( EArray kind, const SSlice& slice )
{GUCEF_TRACE;

    TSliceVector& slices = m_slices[ kind ];
    TSliceVector::const_iterator found = std::find( slices.begin(), slices.end(), slice );
    if ( found != slices.end() )
        return (UInt32) ( found - slices.begin() );
    slices.push_back( slice );
    return (UInt32) slices.size() - 1;
}

/*-------------------------------------------------------------------------*/

void
CDecalArrayCook::GetSurface( const ASSETCONVERTER::CAssetMaterial& material, const CORE::CString& subject, CPlacement& placement )
{GUCEF_TRACE;

    placement.m_roughness = material.m_roughnessFactor;
    placement.m_metalness = material.m_metallicFactor;
    const SPicture* picture = GetPicture( material.m_metallicRoughnessTexture, false );
    if ( GUCEF_NULL == picture )
        return;
    Float64 sums[ 2 ] = { 0.0, 0.0 };
    const UInt32 columns = std::min( picture->width, SurfaceSamples );
    const UInt32 rows = std::min( picture->height, SurfaceSamples );
    for ( UInt32 y=0; y<rows; ++y )
        for ( UInt32 x=0; x<columns; ++x )
        {
            const size_t texel = (size_t) ( y * picture->height / rows ) * picture->width + x * picture->width / columns;
            sums[ 0 ] += picture->texels[ texel * 4 + 1 ];
            sums[ 1 ] += picture->texels[ texel * 4 + 2 ];
        }
    placement.m_roughness *= (Float32) ( sums[ 0 ] / ( rows * columns ) );
    placement.m_metalness *= (Float32) ( sums[ 1 ] / ( rows * columns ) );
    m_report.AddApproximation( COgreNextCooker::TargetName, subject, "a decal of OgreNext has one roughness and one metalness: it gets the mean of its metal roughness texture" );
}

/*-------------------------------------------------------------------------*/

void
CDecalArrayCook::ReportApproximations( const ASSETCONVERTER::CAssetDecal& decal, const ASSETCONVERTER::CAssetMaterial& material, const CORE::CString& subject )
{GUCEF_TRACE;

    const UInt32 affects = GetAffects( decal, material );
    CORE::CString::StringVector missing;
    if ( 0xFFFFFFFFu != decal.layerMask )
        missing.push_back( "the layer mask, because the objects of the scene do not tell their layers" );
    if ( 0 != ( affects & ASSETCONVERTER::CAssetDecal::AFFECTS_OCCLUSION ) )
        missing.push_back( "the occlusion" );
    if ( !missing.empty() )
        m_report.AddApproximation( COgreNextCooker::TargetName, subject, "a decal on OgreNext does not have: " + CORE::StringVectorToString( missing ) + ". The values are in the scene extras" );
}

/*-------------------------------------------------------------------------*/

bool
CDecalArrayCook::Place( UInt32 node, const ASSETCONVERTER::CAssetDecal& decal, const CORE::CString& subject, bool isFirstNode, CPlacement& placement )
{GUCEF_TRACE;

    const CORE::CString& sourceName = COgreNextCooker::TargetName;
    if ( decal.material < 0 || (size_t) decal.material >= m_scene.m_materials.size() )
    {
        m_report.AddWarning( sourceName, subject, "the decal has no material: it is not placed" );
        return false;
    }
    const ASSETCONVERTER::CAssetMaterial& material = m_scene.m_materials[ decal.material ];
    const bool multiplies = ASSETCONVERTER::CAssetMaterial::DECALBLEND_STAIN == material.m_decalBlend;
    const Int32 graph = AddGraph( node, decal, subject, isFirstNode );
    UInt32 affects = multiplies ? (UInt32) ASSETCONVERTER::CAssetDecal::AFFECTS_BASECOLOUR : GetAffects( decal, material );
    if ( graph >= 0 )
        affects &= m_graphs[ graph ]->graph.GetAffects();
    const UInt32 surface = affects & ( ASSETCONVERTER::CAssetDecal::AFFECTS_ROUGHNESS | ASSETCONVERTER::CAssetDecal::AFFECTS_METALLIC );
    const bool hasKinds[ ARRAY_COUNT ] =
    {
        0 != ( affects & ASSETCONVERTER::CAssetDecal::AFFECTS_BASECOLOUR ) || 0 != surface ,
        0 != ( affects & ASSETCONVERTER::CAssetDecal::AFFECTS_NORMAL ) && ( graph >= 0 || CMaterialPlan::IsPicture( m_scene, material.m_normalTexture ) ) ,
        0 != ( affects & ASSETCONVERTER::CAssetDecal::AFFECTS_EMISSIVE ) && ( graph >= 0 || material.m_emissiveFactor[ 0 ] > 0.0f || material.m_emissiveFactor[ 1 ] > 0.0f || material.m_emissiveFactor[ 2 ] > 0.0f )
    };
    if ( !hasKinds[ ARRAY_COLOUR ] && !hasKinds[ ARRAY_NORMAL ] && !hasKinds[ ARRAY_EMISSION ] )
    {
        m_report.AddSkipped( sourceName, subject, "the decal changes nothing that a decal of OgreNext can change: it is in the scene extras only" );
        return false;
    }

    placement.m_isPlaced = true;
    placement.m_ignoresAlphaDiffuse = !hasKinds[ ARRAY_COLOUR ];
    placement.m_multiplies = multiplies;
    placement.m_changes = ( affects & ASSETCONVERTER::CAssetDecal::AFFECTS_BASECOLOUR ) | surface | ( hasKinds[ ARRAY_NORMAL ] ? (UInt32) ASSETCONVERTER::CAssetDecal::AFFECTS_NORMAL : 0 ) |
                          ( hasKinds[ ARRAY_EMISSION ] ? (UInt32) ASSETCONVERTER::CAssetDecal::AFFECTS_EMISSIVE : 0 );
    for ( UInt32 k=0; k<ARRAY_COUNT; ++k )
    {
        SSlice slice;
        if ( hasKinds[ k ] )
        {
            slice.material = decal.material;
            slice.graph = graph;
            slice.isWeighted = ARRAY_COLOUR != k && !hasKinds[ ARRAY_COLOUR ];
            slice.opacity = ARRAY_COLOUR == k || slice.isWeighted ? decal.opacity : 1.0f;
            for ( UInt32 c=0; c<2; ++c )
            {
                slice.uvScale[ c ] = decal.uvScale[ c ];
                slice.uvOffset[ c ] = decal.uvOffset[ c ];
            }
            m_isUsed[ k ] = true;
        }
        placement.m_slices[ k ] = AddSlice( (EArray) k, slice );
    }
    if ( graph < 0 )
        GetSurface( material, subject, placement );
    else
    if ( 0 != surface )
    {
        m_graphs[ graph ]->graph.GetSurface( placement.m_roughness, placement.m_metalness );
        if ( isFirstNode )
            m_report.AddApproximation( sourceName, subject, "a decal of OgreNext has one roughness and one metalness: it gets the mean of its graph" );
    }
    if ( isFirstNode )
        ReportApproximations( decal, material, subject );
    return graph >= 0 && m_graphs[ graph ]->graph.DependsOnPlace();
}

/*-------------------------------------------------------------------------*/

UInt32
CDecalArrayCook::GetSliceSize( EArray kind )
{GUCEF_TRACE;

    Float32 largest = 1.0f;
    for ( size_t s=0; s<m_slices[ kind ].size(); ++s )
    {
        const SSlice& slice = m_slices[ kind ][ s ];
        if ( slice.material < 0 )
            continue;
        if ( slice.graph >= 0 )
        {
            largest = std::max( largest, (Float32) GraphSliceSize );
            const GUCEF::map< CORE::CString, SSource >& pictures = m_graphs[ slice.graph ]->sampler.sources;
            for ( GUCEF::map< CORE::CString, SSource >::const_iterator p = pictures.begin(); p != pictures.end(); ++p )
                largest = std::max( largest, (Float32) std::max( (*p).second.picture->width, (*p).second.picture->height ) );
            continue;
        }
        const ASSETCONVERTER::CAssetMaterial& material = m_scene.m_materials[ slice.material ];
        SSource sources[ 2 ];
        GetSource( GetReference( material, kind ), ARRAY_NORMAL != kind, slice, sources[ 0 ] );
        if ( slice.isWeighted )
            GetSource( material.m_baseColorTexture, true, slice, sources[ 1 ] );
        for ( UInt32 i=0; i<2; ++i )
        {
            if ( GUCEF_NULL == sources[ i ].picture )
                continue;
            const MATH::TFloat32Point2D origin = sources[ i ].transform.TransformPoint2D( MATH::TFloat32Point2D( 0.0f, 0.0f ) );
            const MATH::TFloat32Vector2D along = sources[ i ].transform.TransformPoint2D( MATH::TFloat32Point2D( 1.0f, 0.0f ) ) - origin;
            const MATH::TFloat32Vector2D down = sources[ i ].transform.TransformPoint2D( MATH::TFloat32Point2D( 0.0f, 1.0f ) ) - origin;
            largest = std::max( largest, std::max( fabsf( along.x ), fabsf( down.x ) ) * sources[ i ].picture->width );
            largest = std::max( largest, std::max( fabsf( along.y ), fabsf( down.y ) ) * sources[ i ].picture->height );
        }
    }
    const UInt32 limit = 0 == m_profile.m_maxTextureSize ? (UInt32) MaxSliceSize : std::min( (UInt32) MaxSliceSize, m_profile.m_maxTextureSize );
    UInt32 size = 4;
    while ( size < limit && size + 0.5f < largest )
        size *= 2;
    return size > limit ? std::max( size / 2, (UInt32) 1 ) : size;
}

/*-------------------------------------------------------------------------*/

void
CDecalArrayCook::Evaluate( EArray kind, const SSlice& slice, const SSource& main, const SSource& opacity, Float32 u, Float32 v, Float32 rgba[ 4 ] ) const
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetMaterial& material = m_scene.m_materials[ slice.material ];
    CDecalGraph* graph = slice.graph >= 0 ? &m_graphs[ slice.graph ]->graph : GUCEF_NULL;
    Float32 alpha = 1.0f;
    if ( ARRAY_COLOUR == kind || slice.isWeighted )
    {
        Float32 base[ 4 ];
        if ( GUCEF_NULL != graph )
        {
            graph->GetColour( u, v, base );
            alpha = base[ 3 ];
        }
        else
        {
            opacity.Sample( u, v, base );
            for ( UInt32 c=0; c<3; ++c )
                base[ c ] *= material.m_baseColorFactor[ c ];
            alpha = base[ 3 ] * material.m_baseColorFactor[ 3 ];
            if ( ASSETCONVERTER::ALPHAMODE_MASK == material.m_alphaMode )
                alpha = alpha >= material.m_alphaCutoff ? 1.0f : 0.0f;
        }
        if ( ARRAY_COLOUR == kind )
        {
            const bool isPremultiplied = ASSETCONVERTER::CAssetMaterial::DECALBLEND_ALPHACOMPOSITE == material.m_decalBlend;
            for ( UInt32 c=0; c<3; ++c )
                rgba[ c ] = Limit( isPremultiplied && alpha > 0.0f ? base[ c ] / alpha : base[ c ], 0.0f, 1.0f );
            rgba[ 3 ] = Limit( alpha * slice.opacity, 0.0f, 1.0f );
            return;
        }
        alpha = Limit( alpha * slice.opacity, 0.0f, 1.0f );
    }

    if ( GUCEF_NULL != graph )
    {
        if ( ARRAY_NORMAL == kind )
            graph->GetNormal( u, v, rgba );
        else
            graph->GetEmission( u, v, rgba );
        for ( UInt32 c=0; c<3; ++c )
            rgba[ c ] *= alpha;
        rgba[ 3 ] = 1.0f;
        return;
    }
    main.Sample( u, v, rgba );
    for ( UInt32 c=0; c<3; ++c )
        rgba[ c ] = ARRAY_NORMAL == kind ? ( rgba[ c ] * 2.0f - 1.0f ) * material.m_normalTexture.scale * alpha : rgba[ c ] * material.m_emissiveFactor[ c ] * material.m_emissiveStrength * alpha;
    rgba[ 3 ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

void
CDecalArrayCook::AddWeighted( EArray kind, const Float32 rgba[ 4 ], Float32 sum[ 4 ], Float32 plain[ 3 ] )
{GUCEF_TRACE;

    const Float32 weight = ARRAY_COLOUR == kind ? rgba[ 3 ] : 1.0f;
    for ( UInt32 c=0; c<3; ++c )
    {
        sum[ c ] += rgba[ c ] * weight;
        plain[ c ] += rgba[ c ];
    }
    sum[ 3 ] += rgba[ 3 ];
}

/*-------------------------------------------------------------------------*/

void
CDecalArrayCook::FinishWeighted( EArray kind, Float32 count, const Float32 sum[ 4 ], const Float32 plain[ 3 ], Float32 rgba[ 4 ] )
{GUCEF_TRACE;

    const bool isWeighted = ARRAY_COLOUR == kind && sum[ 3 ] > 0.0f;
    for ( UInt32 c=0; c<3; ++c )
        rgba[ c ] = isWeighted ? sum[ c ] / sum[ 3 ] : plain[ c ] / count;
    rgba[ 3 ] = sum[ 3 ] / count;
}

/*-------------------------------------------------------------------------*/

void
CDecalArrayCook::MakeSlice( EArray kind, const SSlice& slice, UInt32 size, TFloatVector& texels )
{GUCEF_TRACE;

    texels.assign( (size_t) size * size * 4, 0.0f );
    if ( slice.material < 0 )
    {
        for ( size_t t=3; ARRAY_EMISSION == kind && t<texels.size(); t+=4 )
            texels[ t ] = 1.0f;
        return;
    }
    const ASSETCONVERTER::CAssetMaterial& material = m_scene.m_materials[ slice.material ];
    SSource main, opacity;
    if ( ARRAY_COLOUR != kind && slice.graph < 0 )
        GetSource( GetReference( material, kind ), ARRAY_NORMAL != kind, slice, main );
    if ( ( ARRAY_COLOUR == kind || slice.isWeighted ) && slice.graph < 0 )
        GetSource( material.m_baseColorTexture, true, slice, opacity );

    // as many samples as the texel covers texels of the picture
    UInt32 samples = 1;
    if ( slice.graph >= 0 )
    {
        const GUCEF::map< CORE::CString, SSource >& pictures = m_graphs[ slice.graph ]->sampler.sources;
        for ( GUCEF::map< CORE::CString, SSource >::const_iterator p = pictures.begin(); p != pictures.end(); ++p )
            if ( std::max( (*p).second.picture->width, (*p).second.picture->height ) > size )
                samples = 2;
    }
    const SSource* const sources[ 2 ] = { &main, &opacity };
    for ( UInt32 i=0; i<2; ++i )
    {
        if ( GUCEF_NULL == sources[ i ]->picture )
            continue;
        const MATH::TFloat32Point2D origin = sources[ i ]->transform.TransformPoint2D( MATH::TFloat32Point2D( 0.0f, 0.0f ) );
        const MATH::TFloat32Vector2D along = sources[ i ]->transform.TransformPoint2D( MATH::TFloat32Point2D( 1.0f, 0.0f ) ) - origin;
        const MATH::TFloat32Vector2D down = sources[ i ]->transform.TransformPoint2D( MATH::TFloat32Point2D( 0.0f, 1.0f ) ) - origin;
        const Float32 covered = std::max( std::max( fabsf( along.x ), fabsf( down.x ) ) * sources[ i ]->picture->width, std::max( fabsf( along.y ), fabsf( down.y ) ) * sources[ i ]->picture->height ) / size;
        samples = std::max( samples, (UInt32) Limit( ceilf( covered - 0.01f ), 1.0f, (Float32) MaxSamples ) );
    }

    const Float32 step = 1.0f / ( (Float32) size * samples );
    for ( UInt32 y=0; y<size; ++y )
        for ( UInt32 x=0; x<size; ++x )
        {
            Float32 sum[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
            Float32 plain[ 3 ] = { 0.0f, 0.0f, 0.0f };
            for ( UInt32 j=0; j<samples; ++j )
                for ( UInt32 i=0; i<samples; ++i )
                {
                    Float32 rgba[ 4 ];
                    Evaluate( kind, slice, main, opacity, ( x * samples + i + 0.5f ) * step, ( y * samples + j + 0.5f ) * step, rgba );
                    AddWeighted( kind, rgba, sum, plain );
                }
            FinishWeighted( kind, (Float32) ( samples * samples ), sum, plain, &texels[ ( (size_t) y * size + x ) * 4 ] );
        }
}

/*-------------------------------------------------------------------------*/

void
CDecalArrayCook::MakeLevel( EArray kind, const TFloatVector& texels, UInt32 size, TFloatVector& level )
{GUCEF_TRACE;

    const UInt32 half = size / 2;
    level.resize( (size_t) half * half * 4 );
    for ( UInt32 y=0; y<half; ++y )
        for ( UInt32 x=0; x<half; ++x )
        {
            Float32 sum[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
            Float32 plain[ 3 ] = { 0.0f, 0.0f, 0.0f };
            for ( UInt32 j=0; j<2; ++j )
                for ( UInt32 i=0; i<2; ++i )
                    AddWeighted( kind, &texels[ ( (size_t) ( y * 2 + j ) * size + x * 2 + i ) * 4 ], sum, plain );
            FinishWeighted( kind, 4.0f, sum, plain, &level[ ( (size_t) y * half + x ) * 4 ] );
        }
}

/*-------------------------------------------------------------------------*/

bool
CDecalArrayCook::WriteArray( EArray kind, const CORE::CString& stem, TFileCallback addFile, void* context )
{GUCEF_TRACE;

    const CORE::CString name = m_names.MakeFileName( stem + "." + ArrayNames[ kind ], "oitd", CORE::CString( "asset." ) + ArrayNames[ kind ] );
    const TSliceVector& slices = m_slices[ kind ];
    const UInt32 size = GetSliceSize( kind );
    UInt32 levels = 1;
    while ( ( size >> levels ) > 0 )
        ++levels;

    TFloatVector texels, level;
    CORE::CString lightFormat;
    for ( size_t s=0; s<slices.size() && ARRAY_EMISSION == kind && "RGBA16F" != lightFormat; ++s )
    {
        MakeSlice( kind, slices[ s ], size, texels );
        lightFormat = ASSETCONVERTER::CTextureCooker::CombineLightFormats( lightFormat, ASSETCONVERTER::CTextureCooker::GetLightFormat( m_profile, texels, size, size ) );
    }
    const Ogre::PixelFormatGpu lightPixels = "BC6H" == lightFormat ? Ogre::PFG_BC6H_UF16 : ( "R11G11B10F" == lightFormat ? Ogre::PFG_R11G11B10_FLOAT : Ogre::PFG_RGBA16_FLOAT );

    UInt32 limited = 0;
    CORE::CDynamicBuffer bytes;
    try
    {
        const Ogre::PixelFormatGpu format = ARRAY_COLOUR == kind ? Ogre::PFG_RGBA8_UNORM_SRGB : ( ARRAY_NORMAL == kind ? Ogre::PFG_RG8_SNORM : lightPixels );
        Ogre::Image2 image;
        image.createEmptyImage( size, size, (UInt32) slices.size(), Ogre::TextureTypes::Type2DArray, format, (UInt8) levels );
        for ( size_t s=0; s<slices.size(); ++s )
        {
            MakeSlice( kind, slices[ s ], size, texels );
            for ( UInt32 l=0; l<levels; ++l )
            {
                const UInt32 side = size >> l;
                if ( l > 0 )
                {
                    MakeLevel( kind, texels, side * 2, level );
                    texels.swap( level );
                }
                Ogre::TextureBox box = image.getData( (UInt8) l );
                if ( ARRAY_EMISSION == kind )
                {
                    if ( !ASSETCONVERTER::CTextureCooker::StoreLight( texels, side, side, lightFormat, m_profile.m_textureQuality, box.at( 0, 0, s ), box.bytesPerImage, limited ) )
                    {
                        m_report.AddError( COgreNextCooker::TargetName, name, "the light of the decals cannot be written as " + lightFormat );
                        return false;
                    }
                    continue;
                }
                for ( UInt32 y=0; y<side; ++y )
                {
                    void* row = box.at( 0, y, s );
                    const Float32* in = &texels[ (size_t) y * side * 4 ];
                    for ( UInt32 x=0; x<side; ++x, in+=4 )
                    {
                        if ( ARRAY_NORMAL == kind )
                        {
                            Int8* out = static_cast< Int8* >( row ) + x * 2;
                            for ( UInt32 c=0; c<2; ++c )
                                out[ c ] = (Int8) floorf( Limit( in[ c ], -1.0f, 1.0f ) * 127.0f + 0.5f );
                            continue;
                        }
                        UInt8* out = static_cast< UInt8* >( row ) + x * 4;
                        for ( UInt32 c=0; c<4; ++c )
                            out[ c ] = (UInt8) ( Limit( c < 3 ? IMAGE::CPixelMapChannelAccess::LinearToSrgb( in[ c ] ) : in[ c ], 0.0f, 1.0f ) * 255.0f + 0.5f );
                    }
                }
            }
        }
        const Ogre::DataStreamPtr stream = image.encode( "oitd", 0, (UInt8) levels );
        bytes.SetBufferSize( (UInt32) stream->size(), true, false );
        stream->read( bytes.GetBufferPtr(), stream->size() );
        bytes.SetDataSize( (UInt32) stream->size() );
    }
    catch ( const Ogre::Exception& e )
    {
        m_report.AddError( COgreNextCooker::TargetName, name, "the array texture of the decals cannot be made: " + CORE::CString( e.getDescription() ) );
        return false;
    }
    if ( limited > 0 )
        m_report.AddApproximation( COgreNextCooker::TargetName, name, CORE::UInt32ToString( limited ) + " value(s) are beyond the range of the format and are limited to it" );
    if ( !addFile( context, name, bytes, CORE::CString::StringVector() ) )
        return false;
    m_files[ kind ] = name;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDecalArrayCook::IsFull( void ) const
{GUCEF_TRACE;

    return m_slices[ ARRAY_COLOUR ].size() >= MaxSliceCount || m_slices[ ARRAY_NORMAL ].size() >= MaxSliceCount || m_slices[ ARRAY_EMISSION ].size() >= MaxSliceCount;
}

/*-------------------------------------------------------------------------*/

bool
CDecalArrayCook::Cook( const ASSETCONVERTER::CAssetDecal::TDecalVector& decals, const CORE::CString& stem, TFileCallback addFile, void* context )
{GUCEF_TRACE;

    const CORE::CString& sourceName = COgreNextCooker::TargetName;
    m_placements.assign( decals.size(), CPlacement() );
    m_nodePlacements.clear();
    DeleteGraphs();
    m_pictures.clear();
    for ( UInt32 k=0; k<ARRAY_COUNT; ++k )
    {
        m_slices[ k ].clear();
        m_isUsed[ k ] = false;
        m_files[ k ].Clear();
    }

    typedef GUCEF::map< UInt32, TUInt32Vector > TNodesOfDecalMap;
    TNodesOfDecalMap shown;
    for ( size_t n=0; n<m_scene.m_nodes.size(); ++n )
        if ( m_scene.m_nodes[ n ].decal >= 0 && (size_t) m_scene.m_nodes[ n ].decal < decals.size() )
            shown[ (UInt32) m_scene.m_nodes[ n ].decal ].push_back( (UInt32) n );

    GUCEF::set< Int32 > orders;
    for ( TNodesOfDecalMap::const_iterator d = shown.begin(); d != shown.end(); ++d )
    {
        const UInt32 index = (*d).first;
        const TUInt32Vector& nodes = (*d).second;
        const ASSETCONVERTER::CAssetDecal& decal = decals[ index ];
        const CORE::CString subject = decal.name.IsNULLOrEmpty() ? "decal " + CORE::UInt32ToString( index ) : decal.name;
        if ( IsFull() )
        {
            m_report.AddWarning( sourceName, subject, "the asset has more than " + CORE::UInt32ToString( MaxSliceCount ) + " different decals: the decal is in the scene extras only" );
            continue;
        }
        const bool dependsOnPlace = Place( nodes[ 0 ], decal, subject, true, m_placements[ index ] );
        if ( m_placements[ index ].m_isPlaced )
            orders.insert( decal.sortOrder );
        for ( size_t n=1; n<nodes.size() && dependsOnPlace; ++n )
        {
            if ( IsFull() )
            {
                m_report.AddWarning( sourceName, subject, "the asset has more than " + CORE::UInt32ToString( MaxSliceCount ) + " different decals, and the graph of the material depends on the place of the decal: " +
                                     CORE::UInt32ToString( (UInt32) ( nodes.size() - n ) ) + " of its nodes have the picture of the first one" );
                break;
            }
            Place( nodes[ n ], decal, subject, false, m_nodePlacements[ nodes[ n ] ] );
        }
    }
    if ( orders.empty() )
        return true;

    // the orders share the render queues of decals when there are more of them; the scene extras have the order of each decal
    for ( size_t d=0; d<decals.size(); ++d )
        if ( m_placements[ d ].m_isPlaced )
        {
            const size_t rank = (size_t) std::distance( orders.begin(), orders.find( decals[ d ].sortOrder ) );
            m_placements[ d ].m_order = (UInt32) ( orders.size() > OrderCount ? rank * OrderCount / orders.size() : rank );
        }
    for ( GUCEF::map< UInt32, CPlacement >::iterator n = m_nodePlacements.begin(); n != m_nodePlacements.end(); ++n )
        (*n).second.m_order = m_placements[ m_scene.m_nodes[ (*n).first ].decal ].m_order;

    bool ok = true;
    for ( UInt32 k=0; k<ARRAY_COUNT && ok; ++k )
        ok = !m_isUsed[ k ] || WriteArray( (EArray) k, stem, addFile, context );
    for ( size_t g=0; g<m_graphs.size(); ++g )
    {
        const CORE::CString::StringSet& problems = m_graphs[ g ]->graph.GetProblems();
        for ( CORE::CString::StringSet::const_iterator p = problems.begin(); p != problems.end(); ++p )
            m_report.AddApproximation( sourceName, m_scene.m_materials[ m_graphs[ g ]->material ].m_name, "the graph of a decal: " + *p );
    }
    DeleteGraphs();
    m_pictures.clear();
    if ( !ok )
    {
        m_placements.clear();
        m_nodePlacements.clear();
    }
    return ok;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
