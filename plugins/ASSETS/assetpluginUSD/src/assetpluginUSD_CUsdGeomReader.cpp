/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDVERTEXWELDER_H
#include "assetpluginUSD_CUsdVertexWelder.h"
#define GUCEF_ASSETPLUGIN_USD_CUSDVERTEXWELDER_H
#endif /* GUCEF_ASSETPLUGIN_USD_CUSDVERTEXWELDER_H ? */

#include <math.h>

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "assetpluginUSD_CUsdGeomReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static const UInt32 NoElement = 0xFFFFFFFF;

/*-------------------------------------------------------------------------*/

CUsdGeomReader::CUsdGeomReader( CUsdImportContext& context, CUsdShadeReader& shade )
    : m_context( &context )
    , m_shade( &shade )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Int32
CUsdGeomReader::GetMaterialIndex( const CORE::CString& materialPath, bool doubleSided )
{GUCEF_TRACE;

    if ( materialPath.IsNULLOrEmpty() )
        return -1;
    const Int32 index = m_shade->ReadMaterial( materialPath );
    if ( index < 0 || !doubleSided )
        return index;
    ASSETCONVERTER::CAssetScene& scene = m_context->GetScene();
    if ( scene.m_materials[ (size_t) index ].m_doubleSided )
        return index;
    const CORE::CString key = materialPath + "|doubleSided";
    const Int32 known = m_context->Lookup( CUsdImportContext::CACHE_MATERIAL, key );
    if ( known >= 0 )
        return known;
    ASSETCONVERTER::CAssetMaterial copy = scene.m_materials[ (size_t) index ];
    copy.m_doubleSided = true;
    scene.m_materials.push_back( copy );
    const Int32 added = (Int32) scene.m_materials.size() - 1;
    m_context->Remember( CUsdImportContext::CACHE_MATERIAL, key, added );
    return added;
}

/*-------------------------------------------------------------------------*/

void
CUsdGeomReader::ReadFaceGroups( const CUsdPrim& prim, UInt32 faceCount, CORE::CString::StringVector& groups, GUCEF::vector< UInt32 >& faceGroup ) const
{GUCEF_TRACE;

    faceGroup.assign( faceCount, NoElement );
    CORE::CString::StringVector children;
    prim.GetChildNames( children );
    for ( size_t c=0; c<children.size(); ++c )
    {
        CUsdPrim subset;
        if ( !prim.GetChild( children[ c ], subset ) || subset.GetTypeName() != "GeomSubset" )
            continue;
        CORE::CString elementType;
        if ( CUsdAttributeReader::GetText( subset, "elementType", elementType ) && elementType != "face" )
            continue;
        CORE::CString family;
        CUsdAttributeReader::GetText( subset, "familyName", family );
        if ( family != "materialBind" && !subset.HasProperty( "material:binding" ) )
            continue;
        GUCEF::vector< Int64 > faces;
        if ( !CUsdAttributeReader::GetIntegers( subset, "indices", faces ) )
            continue;
        const CORE::CString materialPath = m_shade->FindBoundMaterialPath( subset );
        UInt32 group = NoElement;
        for ( size_t g=0; g<groups.size(); ++g )
            if ( groups[ g ] == materialPath )
                group = (UInt32) g;
        if ( NoElement == group )
        {
            groups.push_back( materialPath );
            group = (UInt32) groups.size() - 1;
        }
        for ( size_t f=0; f<faces.size(); ++f )
            if ( faces[ f ] >= 0 && faces[ f ] < (Int64) faceCount && NoElement == faceGroup[ (size_t) faces[ f ] ] )
                faceGroup[ (size_t) faces[ f ] ] = group;
    }

    // the faces the subsets do not hold have the material of the mesh
    bool rest = false;
    for ( size_t f=0; f<faceGroup.size(); ++f )
        if ( NoElement == faceGroup[ f ] )
            rest = true;
    if ( rest || groups.empty() )
    {
        const CORE::CString materialPath = m_shade->FindBoundMaterialPath( prim );
        UInt32 group = NoElement;
        for ( size_t g=0; g<groups.size(); ++g )
            if ( groups[ g ] == materialPath )
                group = (UInt32) g;
        if ( NoElement == group )
        {
            groups.push_back( materialPath );
            group = (UInt32) groups.size() - 1;
        }
        for ( size_t f=0; f<faceGroup.size(); ++f )
            if ( NoElement == faceGroup[ f ] )
                faceGroup[ f ] = group;
    }
}

/*-------------------------------------------------------------------------*/

void
CUsdGeomReader::ComputePointNormals( const GUCEF::vector< Float64 >& points, const GUCEF::vector< Int64 >& counts, const GUCEF::vector< Int64 >& corners, bool flip, GUCEF::vector< Float64 >& normals )
{GUCEF_TRACE;

    normals.assign( points.size(), 0.0 );
    size_t start = 0;
    for ( size_t f=0; f<counts.size(); ++f )
    {
        const size_t n = (size_t) counts[ f ];
        for ( size_t k=1; k+1<n; ++k )
        {
            const size_t a = (size_t) corners[ start ] * 3;
            const size_t b = (size_t) corners[ start + k ] * 3;
            const size_t c = (size_t) corners[ start + k + 1 ] * 3;
            const Float64 e1x = points[ b ] - points[ a ], e1y = points[ b + 1 ] - points[ a + 1 ], e1z = points[ b + 2 ] - points[ a + 2 ];
            const Float64 e2x = points[ c ] - points[ a ], e2y = points[ c + 1 ] - points[ a + 1 ], e2z = points[ c + 2 ] - points[ a + 2 ];
            const Float64 nx = e1y * e2z - e1z * e2y;
            const Float64 ny = e1z * e2x - e1x * e2z;
            const Float64 nz = e1x * e2y - e1y * e2x;
            const size_t vertices[ 3 ] = { a, b, c };
            for ( UInt32 v=0; v<3; ++v )
            {
                normals[ vertices[ v ] ] += nx;
                normals[ vertices[ v ] + 1 ] += ny;
                normals[ vertices[ v ] + 2 ] += nz;
            }
        }
        start += n;
    }
    for ( size_t p=0; p+2<normals.size(); p+=3 )
    {
        Float64 length = sqrt( normals[ p ] * normals[ p ] + normals[ p + 1 ] * normals[ p + 1 ] + normals[ p + 2 ] * normals[ p + 2 ] );
        if ( length <= 0.0 )
        {
            normals[ p ] = 0.0; normals[ p + 1 ] = 1.0; normals[ p + 2 ] = 0.0;
            continue;
        }
        if ( flip )
            length = -length;
        normals[ p ] /= length; normals[ p + 1 ] /= length; normals[ p + 2 ] /= length;
    }
}

/*-------------------------------------------------------------------------*/

bool
CUsdGeomReader::ReadMesh( const CUsdPrim& prim, ASSETCONVERTER::CAssetMesh& mesh, GUCEF::vector< GUCEF::vector< UInt32 > >& pointIndices )
{GUCEF_TRACE;

    const CORE::CString subject = prim.GetPath().GetText();
    GUCEF::vector< Float64 > points;
    GUCEF::vector< Int64 > counts;
    GUCEF::vector< Int64 > corners;
    if ( !CUsdAttributeReader::GetNumbers( prim, "points", points ) || points.size() < 9 ||
         !CUsdAttributeReader::GetIntegers( prim, "faceVertexCounts", counts ) || !CUsdAttributeReader::GetIntegers( prim, "faceVertexIndices", corners ) )
    {
        m_context->Skipped( subject, "The mesh has no points or no faces" );
        return false;
    }
    const UInt32 pointCount = (UInt32) ( points.size() / 3 );
    UInt64 total = 0;
    for ( size_t f=0; f<counts.size(); ++f )
    {
        if ( counts[ f ] < 0 )
        {
            m_context->Warning( subject, "The mesh has a face with a negative number of corners: the mesh is not converted" );
            return false;
        }
        total += (UInt64) counts[ f ];
    }
    if ( total != (UInt64) corners.size() )
    {
        m_context->Warning( subject, "The face vertex counts add up to " + CORE::UInt64ToString( total ) + " corners and the mesh has " + CORE::UInt64ToString( (UInt64) corners.size() ) + ": the mesh is not converted" );
        return false;
    }
    for ( size_t c=0; c<corners.size(); ++c )
    {
        if ( corners[ c ] < 0 || corners[ c ] >= (Int64) pointCount )
        {
            m_context->Warning( subject, "A face uses the point " + CORE::Int64ToString( corners[ c ] ) + " and the mesh has " + CORE::UInt32ToString( pointCount ) + " points: the mesh is not converted" );
            return false;
        }
    }

    CORE::CString text;
    const bool leftHanded = CUsdAttributeReader::GetText( prim, "orientation", text ) && text == "leftHanded";
    bool doubleSided = false;
    CUsdAttributeReader::GetBool( prim, "doubleSided", doubleSided );
    if ( CUsdAttributeReader::GetText( prim, "subdivisionScheme", text ) && !text.IsNULLOrEmpty() && text != "none" )
        m_context->ApproximatedOnce( "subdivision", subject, "The mesh has the subdivision scheme " + text + ": the cage is converted, the surface is not refined" );

    // the streams of the vertices
    CUsdPrimvar normals;
    const bool hasNormals = normals.Read( prim, "primvars:normals", 3, CUsdPrimvar::INTERPOLATION_VERTEX ) || normals.Read( prim, "normals", 3, CUsdPrimvar::INTERPOLATION_VERTEX );
    GUCEF::vector< Float64 > generated;
    if ( !hasNormals )
    {
        ComputePointNormals( points, counts, corners, leftHanded, generated );
        m_context->ApproximatedOnce( "normals", subject, "The mesh has no normals: smooth normals are made from the faces" );
    }
    CUsdPrimvar uvs[ ASSETCONVERTER::CAssetSubMesh::MaxUvSets ];
    CORE::CString::StringVector properties;
    prim.GetPropertyNames( properties );
    for ( size_t p=0; p<properties.size(); ++p )
    {
        const CORE::CString& property = properties[ p ];
        if ( !property.StartsWith( "primvars:" ) || property.EndsWith( ":indices" ) )
            continue;
        const CORE::CString name = property.SubstrFromRange( 9, property.Length() );
        if ( name.HasChar( ':' ) >= 0 )
            continue;
        CUsdValue typeName;
        if ( !prim.GetPropertyMetadata( property, "typeName", typeName ) )
            continue;
        const CORE::CString type = typeName.GetString();
        if ( type.HasSubstr( "texCoord2" ) < 0 && !type.StartsWith( "float2" ) )
            continue;
        const UInt32 set = m_context->GetUvSetIndex( name );
        if ( set >= ASSETCONVERTER::CAssetSubMesh::MaxUvSets )
        {
            m_context->SkippedOnce( "uvsets", subject, "The mesh has more texture coordinate sets than the " + CORE::UInt32ToString( ASSETCONVERTER::CAssetSubMesh::MaxUvSets ) + " of the model: the later sets are left out" );
            continue;
        }
        uvs[ set ].Read( prim, property, 2, CUsdPrimvar::INTERPOLATION_CONSTANT );
    }
    CUsdPrimvar colours;
    CUsdPrimvar opacities;
    const bool hasColours = colours.Read( prim, "primvars:displayColor", 3, CUsdPrimvar::INTERPOLATION_CONSTANT );
    const bool hasOpacities = opacities.Read( prim, "primvars:displayOpacity", 1, CUsdPrimvar::INTERPOLATION_CONSTANT );

    // faces
    GUCEF::vector< UInt32 > faceStart;
    faceStart.reserve( counts.size() + 1 );
    UInt32 position = 0;
    for ( size_t f=0; f<counts.size(); ++f )
    {
        faceStart.push_back( position );
        position += (UInt32) counts[ f ];
    }
    faceStart.push_back( position );
    CORE::CString::StringVector groups;
    GUCEF::vector< UInt32 > faceGroup;
    ReadFaceGroups( prim, (UInt32) counts.size(), groups, faceGroup );

    mesh.name = prim.GetName();
    const UInt32 tupleSize = 8;
    bool colourIgnored = false;
    for ( size_t g=0; g<groups.size(); ++g )
    {
        ASSETCONVERTER::CAssetSubMesh sub;
        GUCEF::vector< UInt32 > source;
        CUsdVertexWelder welder( tupleSize );
        const bool useColours = groups[ g ].IsNULLOrEmpty() && ( hasColours || hasOpacities );
        // the display color is the colour of a surface without a material
        sub.m_coloursAreBaseColour = useColours;
        if ( !groups[ g ].IsNULLOrEmpty() && hasColours )
            colourIgnored = true;
        for ( size_t f=0; f<counts.size(); ++f )
        {
            if ( faceGroup[ f ] != g || counts[ f ] < 3 )
                continue;
            const UInt32 n = (UInt32) counts[ f ];
            GUCEF::vector< UInt32 > vertices;
            for ( UInt32 k=0; k<n; ++k )
            {
                const UInt32 corner = faceStart[ f ] + k;
                const UInt32 point = (UInt32) corners[ corner ];
                UInt32 tuple[ 8 ];
                tuple[ 0 ] = point;
                const Int64 normalElement = hasNormals ? normals.FindElement( corner, point, (UInt32) f ) : (Int64) point;
                tuple[ 1 ] = normalElement < 0 ? NoElement : (UInt32) normalElement;
                for ( UInt32 s=0; s<ASSETCONVERTER::CAssetSubMesh::MaxUvSets; ++s )
                {
                    const Int64 element = uvs[ s ].IsValid() ? uvs[ s ].FindElement( corner, point, (UInt32) f ) : -1;
                    tuple[ 2 + s ] = element < 0 ? NoElement : (UInt32) element;
                }
                const Int64 colourElement = useColours && hasColours ? colours.FindElement( corner, point, (UInt32) f ) : -1;
                const Int64 opacityElement = useColours && hasOpacities ? opacities.FindElement( corner, point, (UInt32) f ) : -1;
                tuple[ 6 ] = colourElement < 0 ? NoElement : (UInt32) colourElement;
                tuple[ 7 ] = opacityElement < 0 ? NoElement : (UInt32) opacityElement;
                bool added = false;
                const UInt32 vertex = welder.GetOrAdd( tuple, added );
                vertices.push_back( vertex );
                if ( !added )
                    continue;

                source.push_back( point );
                sub.m_positions.push_back( (Float32) points[ (size_t) point * 3 ] );
                sub.m_positions.push_back( (Float32) points[ (size_t) point * 3 + 1 ] );
                sub.m_positions.push_back( (Float32) points[ (size_t) point * 3 + 2 ] );
                Float64 normal[ 3 ] = { 0.0, 1.0, 0.0 };
                if ( hasNormals )
                {
                    if ( normalElement >= 0 )
                        for ( UInt32 c=0; c<3; ++c )
                            normal[ c ] = normals.GetNumber( (UInt32) normalElement, c );
                }
                else
                {
                    for ( UInt32 c=0; c<3; ++c )
                        normal[ c ] = generated[ (size_t) point * 3 + c ];
                }
                const Float64 length = sqrt( normal[ 0 ] * normal[ 0 ] + normal[ 1 ] * normal[ 1 ] + normal[ 2 ] * normal[ 2 ] );
                for ( UInt32 c=0; c<3; ++c )
                    sub.m_normals.push_back( length > 0.0 ? (Float32) ( normal[ c ] / length ) : (Float32) normal[ c ] );
                for ( UInt32 s=0; s<ASSETCONVERTER::CAssetSubMesh::MaxUvSets; ++s )
                {
                    if ( !uvs[ s ].IsValid() )
                        continue;
                    const bool has = tuple[ 2 + s ] != NoElement;
                    sub.m_uvSets[ s ].push_back( has ? (Float32) uvs[ s ].GetNumber( tuple[ 2 + s ], 0 ) : 0.0f );
                    sub.m_uvSets[ s ].push_back( has ? (Float32) ( 1.0 - uvs[ s ].GetNumber( tuple[ 2 + s ], 1 ) ) : 0.0f );
                }
                if ( useColours )
                {
                    for ( UInt32 c=0; c<3; ++c )
                        sub.m_colours.push_back( NoElement != tuple[ 6 ] ? (Float32) colours.GetNumber( tuple[ 6 ], c ) : 1.0f );
                    sub.m_colours.push_back( NoElement != tuple[ 7 ] ? (Float32) opacities.GetNumber( tuple[ 7 ], 0 ) : 1.0f );
                }
            }
            for ( UInt32 k=1; k+1<n; ++k )
            {
                sub.m_indices.push_back( vertices[ 0 ] );
                sub.m_indices.push_back( vertices[ leftHanded ? k + 1 : k ] );
                sub.m_indices.push_back( vertices[ leftHanded ? k : k + 1 ] );
            }
        }
        if ( sub.m_indices.empty() )
            continue;
        sub.m_materialIndex = GetMaterialIndex( groups[ g ], doubleSided );
        mesh.subMeshes.push_back( sub );
        pointIndices.push_back( source );
    }
    if ( colourIgnored )
        m_context->ApproximatedOnce( "displaycolor", subject, "The mesh has a display color and a material: the display color is left out" );
    if ( mesh.subMeshes.empty() )
    {
        m_context->Skipped( subject, "The mesh has no faces with three or more corners" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdGeomReader::ReadCamera( const CUsdPrim& prim, ASSETCONVERTER::CAssetCamera& camera )
{GUCEF_TRACE;

    camera = ASSETCONVERTER::CAssetCamera();
    camera.name = prim.GetName();
    CORE::CString projection;
    CUsdAttributeReader::GetText( prim, "projection", projection );
    camera.projection = projection == "orthographic" ? ASSETCONVERTER::CAssetCamera::PROJECTION_ORTHOGRAPHIC : ASSETCONVERTER::CAssetCamera::PROJECTION_PERSPECTIVE;

    // the focal length and the apertures are in tenths of a scene unit
    Float64 focalLength = 50.0, horizontalAperture = 20.955, verticalAperture = 15.2908;
    CUsdAttributeReader::GetReal( prim, "focalLength", focalLength );
    CUsdAttributeReader::GetReal( prim, "horizontalAperture", horizontalAperture );
    CUsdAttributeReader::GetReal( prim, "verticalAperture", verticalAperture );
    const Float64 millimetres = m_context->GetMetersPerUnit() * 100.0;
    camera.focalLength = (Float32) ( focalLength * millimetres );
    camera.sensorWidth = (Float32) ( horizontalAperture * millimetres );
    camera.sensorHeight = (Float32) ( verticalAperture * millimetres );
    camera.horizontalFov = ASSETCONVERTER::CAssetCamera::GetFovFromFocalLength( (Float32) focalLength, (Float32) horizontalAperture );
    camera.aspectRatio = verticalAperture > 0.0 ? (Float32) ( horizontalAperture / verticalAperture ) : 1.0f;
    camera.constrainAspectRatio = true;
    camera.orthoWidth = (Float32) ( horizontalAperture * 0.1 );

    Float64 clipping[ 2 ] = { 1.0, 1000000.0 };
    CUsdAttributeReader::GetVector( prim, "clippingRange", 2, clipping );
    camera.nearClip = (Float32) clipping[ 0 ];
    camera.farClip = (Float32) clipping[ 1 ];
    Float64 value = 0.0;
    if ( CUsdAttributeReader::GetReal( prim, "fStop", value ) )
        camera.aperture = (Float32) value;
    if ( CUsdAttributeReader::GetReal( prim, "focusDistance", value ) )
        camera.focusDistance = (Float32) value;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
