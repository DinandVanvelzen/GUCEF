/*
 *  assetpluginUNREAL: Reads the BSP model of a level and its model components from an editor package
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMODELREADER_H
#include "assetpluginUNREAL_CUnrealModelReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMODELREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMODELREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALARCHIVEREADER_H
#include "assetpluginUNREAL_CUnrealArchiveReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALARCHIVEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALARCHIVEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#include "assetpluginUNREAL_CUnrealPropertyReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H
#include "assetpluginUNREAL_UnrealVersions.h"
#define GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H ? */

#include "assetpluginUNREAL_CUnrealCustomVersionIds.h"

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealModelReader::CUnrealModelReader( void )
    : m_error()
    , m_notes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

namespace {

/** The lowest file version of the engine whose layout of the model is read: the oldest one measured in the store */
static const Int32 FirstReadUe4Version = 451;

/** The version of the rendering custom version from which the vertex buffer of the model holds full precision tangents (IncreaseNormalPrecision) */
static const Int32 RenderingIncreaseNormalPrecision = 26;

/** The versions of the rendering custom version of the element layouts of a model component (MapBuildDataSeparatePackage, FixedBSPLightmaps) */
static const Int32 RenderingMapBuildDataSeparatePackage = 9;
static const Int32 RenderingFixedBspLightmaps = 12;

/** PKG_FilterEditorOnly: a package saved without the editor only data */
static const UInt32 PackageFilterEditorOnly = 0x80000000;

/** The object path of a package index: an import or an export, empty for none */
CORE::CString
PathOfIndex( const CUnrealPackage& package, Int32 reference )
{GUCEF_TRACE;

    const CUnrealPackageIndex index( reference );
    if ( index.IsImport() && index.ToImportIndex() < package.GetImports().size() )
        return package.GetImportPath( index.ToImportIndex() );
    if ( index.IsExport() && index.ToExportIndex() < package.GetExports().size() )
        return package.GetExportPath( index.ToExportIndex() );
    return CORE::CString();
}

/** The name of the object of a package index (the actor of a surface), empty for none */
CORE::CString
NameOfIndex( const CUnrealPackage& package, Int32 reference )
{GUCEF_TRACE;

    const CUnrealPackageIndex index( reference );
    if ( index.IsImport() && index.ToImportIndex() < package.GetImports().size() )
        return package.GetImports()[ index.ToImportIndex() ].objectName;
    if ( index.IsExport() && index.ToExportIndex() < package.GetExports().size() )
        return package.GetExports()[ index.ToExportIndex() ].objectName;
    return CORE::CString();
}

/** A bulk array header: the size of the elements and their count; false with the reason when it does not describe 'elementBytes' sized elements */
bool
ReadBulkHeader( CUnrealArchiveReader& reader, UInt32 elementBytes, const char* what, Int32& count, CORE::CString& error )
{GUCEF_TRACE;

    const Int32 elementSize = reader.ReadInt32();
    count = reader.ReadInt32();
    if ( reader.HasError() )
    {
        error = CORE::CString( "The " ) + what + " of the model are cut off: " + reader.GetError();
        return false;
    }
    if ( elementSize != (Int32) elementBytes )
    {
        error = CORE::CString( "The " ) + what + " of the model have elements of " + CORE::Int32ToString( elementSize ) + " bytes, this reader knows " + CORE::UInt32ToString( elementBytes ) + ": the layout is not read";
        return false;
    }
    if ( count < 0 || !reader.CheckCount( (UInt64) count, elementBytes, what ) )
    {
        error = CORE::CString( "The count of the " ) + what + " of the model is damaged: " + reader.GetError();
        return false;
    }
    return true;
}

/** The decoded value of a packed normal component (a byte with the 0..255 range around 127.5) */
Float32
UnpackByte( UInt32 packed, UInt32 shift )
{GUCEF_TRACE;

    return (Float32) ( (Float64) ( ( packed >> shift ) & 0xFF ) / 127.5 - 1.0 );
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------*/

Int32
CUnrealModelReader::FindLevelModel( CUnrealPackage& package, UInt32 levelExport )
{GUCEF_TRACE;

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    for ( size_t e=0; e<exports.size(); ++e )
        if ( exports[ e ].outerIndex.IsExport() && exports[ e ].outerIndex.ToExportIndex() == levelExport && "Model" == package.GetClassName( exports[ e ] ) )
            return (Int32) e;
    return -1;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealModelReader::Read( CUnrealPackage& package, UInt32 modelExport, CUnrealModel& out )
{GUCEF_TRACE;

    m_notes.clear();
    m_error.Clear();
    if ( modelExport >= package.GetExports().size() )
    {
        m_error = "The model export is not in the package";
        return false;
    }
    const CUnrealVersionContext& versions = package.GetVersions();
    if ( versions.GetUe4Version() < FirstReadUe4Version )
    {
        m_error = "The model of a package with file version " + CORE::Int32ToString( versions.GetUe4Version() ) + " is not read: the layout is known from " + CORE::Int32ToString( FirstReadUe4Version ) + " on";
        return false;
    }

    CUnrealArchiveReader reader;
    if ( !package.OpenExportRange( modelExport, reader ) )
    {
        m_error = "The data of the model export cannot be opened";
        return false;
    }
    CORE::CDataNode root( "root" );
    CUnrealPropertyReader properties( package );
    if ( !properties.ReadExport( reader, root, "Model" ) )
    {
        m_error = "The properties of the model cannot be read: " + reader.GetError();
        return false;
    }
    const CUnrealPackage::TExportVector& exports = package.GetExports();
    if ( versions.IsAtLeast( UE5_SCRIPT_SERIALIZATION_OFFSET ) && exports[ modelExport ].scriptSerializationEndOffset > 0 )
    {
        const UInt64 nativeStart = reader.GetStart() + (UInt64) exports[ modelExport ].scriptSerializationEndOffset;
        if ( nativeStart > reader.GetPosition() && !reader.Seek( nativeStart ) )
        {
            m_error = "The script end offset of the model lies outside the export";
            return false;
        }
    }

    CUnrealModel model;
    model.name = exports[ modelExport ].objectName;
    const bool ue5Bounds = versions.IsAtLeast( UE5_LARGE_WORLD_COORDINATES );

    // UObject: the guid flag, then the strip flags and the bounds
    if ( reader.ReadBool32() )
    {
        CUnrealGuid guid;
        reader.ReadGuid( guid );
    }
    const UInt8 globalStrip = reader.ReadUInt8();
    const UInt8 classStrip = reader.ReadUInt8();
    if ( 0 != globalStrip || 0 != classStrip )
    {
        m_error = "The model has strip flags " + CORE::UInt32ToString( globalStrip ) + "/" + CORE::UInt32ToString( classStrip ) + ": the layout of a stripped model is not read";
        return false;
    }
    for ( UInt32 a=0; a<3; ++a )
        model.boundsOrigin[ a ] = ue5Bounds ? reader.ReadFloat64() : (Float64) reader.ReadFloat32();
    for ( UInt32 a=0; a<3; ++a )
        model.boundsExtent[ a ] = ue5Bounds ? reader.ReadFloat64() : (Float64) reader.ReadFloat32();
    model.boundsRadius = ue5Bounds ? reader.ReadFloat64() : (Float64) reader.ReadFloat32();
    if ( reader.HasError() )
    {
        m_error = "The bounds of the model are cut off: " + reader.GetError();
        return false;
    }

    // the vectors, points and nodes
    Int32 count = 0;
    if ( !ReadBulkHeader( reader, 12, "vectors", count, m_error ) )
        return false;
    model.vectors.resize( (size_t) count * 3 );
    for ( size_t v=0; v<model.vectors.size(); ++v )
        model.vectors[ v ] = reader.ReadFloat32();
    if ( !ReadBulkHeader( reader, 12, "points", count, m_error ) )
        return false;
    model.points.resize( (size_t) count * 3 );
    for ( size_t v=0; v<model.points.size(); ++v )
        model.points[ v ] = reader.ReadFloat32();
    if ( !ReadBulkHeader( reader, 64, "nodes", count, m_error ) )
        return false;
    model.nodes.resize( (size_t) count );
    for ( size_t n=0; n<model.nodes.size(); ++n )
    {
        CUnrealModel::SNode& node = model.nodes[ n ];
        for ( UInt32 c=0; c<4; ++c )
            node.plane[ c ] = reader.ReadFloat32();
        node.iVertPool = reader.ReadInt32();
        node.iSurf = reader.ReadInt32();
        node.iVertexIndex = reader.ReadInt32();
        node.componentIndex = reader.ReadUInt16();
        node.componentNodeIndex = reader.ReadUInt16();
        node.componentElementIndex = reader.ReadInt32();
        reader.Skip( 16 );                          // iBack, iFront, iPlane, iCollisionBound
        reader.Skip( 2 );                           // iZone0, iZone1
        node.numVertices = reader.ReadUInt8();
        node.flags = reader.ReadUInt8();
        reader.Skip( 8 );                           // iLeaf0, iLeaf1
    }
    if ( reader.HasError() )
    {
        m_error = "The data of the model is cut off: " + reader.GetError();
        return false;
    }

    // the surfaces follow the nodes, behind an owner reference in older packages: the layout that ends in a vertex array of 24 byte elements is the one
    const UInt64 afterNodes = reader.GetPosition();
    bool layoutRead = false;
    for ( UInt32 attempt=0; attempt<2 && !layoutRead; ++attempt )
    {
        const bool withOwner = ( 0 == attempt ) == ( versions.GetUe4Version() < 500 );
        if ( !reader.Seek( afterNodes ) )
            break;
        if ( withOwner )
            reader.ReadInt32();
        const Int32 surfCount = reader.ReadInt32();
        if ( reader.HasError() || surfCount < 0 || !reader.CheckCount( (UInt64) surfCount, 56, "surfaces" ) )
            continue;
        CUnrealModel candidate;
        candidate.surfs.resize( (size_t) surfCount );
        for ( size_t sf=0; sf<candidate.surfs.size(); ++sf )
        {
            CUnrealModel::SSurf& surf = candidate.surfs[ sf ];
            surf.materialPath = PathOfIndex( package, reader.ReadInt32() );
            surf.polyFlags = reader.ReadUInt32();
            surf.pBase = reader.ReadInt32();
            surf.vNormal = reader.ReadInt32();
            surf.vTextureU = reader.ReadInt32();
            surf.vTextureV = reader.ReadInt32();
            reader.ReadInt32();                     // iBrushPoly
            surf.actorName = NameOfIndex( package, reader.ReadInt32() );
            reader.Skip( 16 + 4 + 4 );              // plane, light map scale, light map index
        }
        const Int32 elementSize = reader.ReadInt32();
        if ( reader.HasError() || 24 != elementSize )
            continue;
        model.surfs.swap( candidate.surfs );
        layoutRead = true;
    }
    if ( !layoutRead )
    {
        m_error = "The surfaces of the model are not in a layout this reader knows (with or without the owner reference before them, followed by the vertex pool of 24 byte elements)";
        return false;
    }

    // the vertex pool (not needed: the vertex buffer holds the positions), the shared sides and the editor only data
    const Int32 poolCount = reader.ReadInt32();
    if ( poolCount < 0 || !reader.CheckCount( (UInt64) poolCount, 24, "vertex pool" ) || !reader.Skip( (UInt64) poolCount * 24 ) )
    {
        m_error = "The vertex pool of the model is damaged: " + reader.GetError();
        return false;
    }
    reader.ReadInt32();                             // NumSharedSides
    if ( 0 == ( package.GetSummary().packageFlags & PackageFilterEditorOnly ) )
    {
        reader.ReadInt32();                         // Polys
        for ( UInt32 bulk=0; bulk<2; ++bulk )       // LeafHulls, Leaves
        {
            const Int32 elementSize = reader.ReadInt32();
            const Int32 leafCount = reader.ReadInt32();
            if ( reader.HasError() || elementSize != 4 || leafCount < 0 || !reader.CheckCount( (UInt64) leafCount, 4, "leaves" ) || !reader.Skip( (UInt64) leafCount * 4 ) )
            {
                m_error = "The editor data of the model is not in the layout this reader knows: " + reader.GetError();
                return false;
            }
        }
    }
    reader.ReadInt32();                             // RootOutside
    reader.ReadInt32();                             // Linked
    reader.ReadUInt32();                            // NumUniqueVertices
    if ( reader.HasError() )
    {
        m_error = "The data of the model is cut off: " + reader.GetError();
        return false;
    }

    // the vertex buffer
    const Int32 rendering = versions.GetCustomVersion( CUnrealCustomVersionIds::RenderingObjectVersion() );
    if ( rendering >= RenderingIncreaseNormalPrecision )
    {
        count = reader.ReadInt32();
        if ( reader.HasError() || count < 0 || !reader.CheckCount( (UInt64) count, 56, "vertices" ) )
        {
            m_error = "The vertex buffer of the model is damaged: " + reader.GetError();
            return false;
        }
        model.vertices.resize( (size_t) count );
        for ( size_t v=0; v<model.vertices.size(); ++v )
        {
            CUnrealModel::SVertex& vertex = model.vertices[ v ];
            for ( UInt32 c=0; c<3; ++c ) vertex.position[ c ] = reader.ReadFloat32();
            for ( UInt32 c=0; c<3; ++c ) vertex.tangentX[ c ] = reader.ReadFloat32();
            for ( UInt32 c=0; c<4; ++c ) vertex.tangentZ[ c ] = reader.ReadFloat32();
            for ( UInt32 c=0; c<2; ++c ) vertex.uv[ c ] = reader.ReadFloat32();
            for ( UInt32 c=0; c<2; ++c ) vertex.lightMapUv[ c ] = reader.ReadFloat32();
        }
    }
    else
    {
        if ( !ReadBulkHeader( reader, 36, "vertices", count, m_error ) )
            return false;
        model.vertices.resize( (size_t) count );
        for ( size_t v=0; v<model.vertices.size(); ++v )
        {
            CUnrealModel::SVertex& vertex = model.vertices[ v ];
            for ( UInt32 c=0; c<3; ++c ) vertex.position[ c ] = reader.ReadFloat32();
            const UInt32 packedX = reader.ReadUInt32();
            const UInt32 packedZ = reader.ReadUInt32();
            for ( UInt32 c=0; c<3; ++c ) vertex.tangentX[ c ] = UnpackByte( packedX, c * 8 );
            for ( UInt32 c=0; c<4; ++c ) vertex.tangentZ[ c ] = UnpackByte( packedZ, c * 8 );
            for ( UInt32 c=0; c<2; ++c ) vertex.uv[ c ] = reader.ReadFloat32();
            for ( UInt32 c=0; c<2; ++c ) vertex.lightMapUv[ c ] = reader.ReadFloat32();
        }
    }
    if ( reader.HasError() )
    {
        m_error = "The vertex buffer of the model is cut off: " + reader.GetError();
        return false;
    }
    if ( model.vertices.empty() && !model.nodes.empty() )
        m_notes.push_back( "The model holds nodes but no vertex buffer: nothing can be drawn from it" );

    out = model;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealModelReader::ReadComponent( CUnrealPackage& package, UInt32 modelComponentExport, CUnrealModel::SComponent& out )
{GUCEF_TRACE;

    m_notes.clear();
    m_error.Clear();
    if ( modelComponentExport >= package.GetExports().size() )
    {
        m_error = "The model component export is not in the package";
        return false;
    }
    const CUnrealVersionContext& versions = package.GetVersions();
    const Int32 rendering = versions.GetCustomVersion( CUnrealCustomVersionIds::RenderingObjectVersion() );
    if ( rendering < RenderingMapBuildDataSeparatePackage )
    {
        m_notes.push_back( "The light maps of the model component " + package.GetExports()[ modelComponentExport ].objectName + " are stored inline (legacy BSP light maps): they are not read" );
        return false;
    }
    if ( rendering < RenderingFixedBspLightmaps )
    {
        m_error = "The elements of a model component with rendering version " + CORE::Int32ToString( rendering ) + " are not in a layout this reader knows";
        return false;
    }

    CUnrealArchiveReader reader;
    if ( !package.OpenExportRange( modelComponentExport, reader ) )
    {
        m_error = "The data of the model component export cannot be opened";
        return false;
    }
    CORE::CDataNode root( "root" );
    CUnrealPropertyReader properties( package );
    if ( !properties.ReadExport( reader, root, "ModelComponent" ) )
    {
        m_error = "The properties of the model component cannot be read: " + reader.GetError();
        return false;
    }
    const CUnrealPackage::TExportVector& exports = package.GetExports();
    if ( versions.IsAtLeast( UE5_SCRIPT_SERIALIZATION_OFFSET ) && exports[ modelComponentExport ].scriptSerializationEndOffset > 0 )
    {
        const UInt64 nativeStart = reader.GetStart() + (UInt64) exports[ modelComponentExport ].scriptSerializationEndOffset;
        if ( nativeStart > reader.GetPosition() && !reader.Seek( nativeStart ) )
        {
            m_error = "The script end offset of the model component lies outside the export";
            return false;
        }
    }
    if ( reader.ReadBool32() )
    {
        CUnrealGuid guid;
        reader.ReadGuid( guid );
    }
    if ( versions.GetCustomVersion( CUnrealCustomVersionIds::FortniteReleaseBranchObjectVersion() ) >= 4 )
    {
        const Int32 ucsCount = reader.ReadInt32();
        if ( ucsCount < 0 || !reader.CheckCount( (UInt64) ucsCount, 28, "UCSModifiedProperties" ) || !reader.Skip( (UInt64) ucsCount * 28 ) )
        {
            m_error = "The construction script property list of the model component is damaged: " + reader.GetError();
            return false;
        }
    }
    reader.ReadInt32();                             // the model
    const Int32 elementCount = reader.ReadInt32();
    if ( reader.HasError() || elementCount < 0 || !reader.CheckCount( (UInt64) elementCount, 16 + 4 + 4 + 4, "elements" ) )
    {
        m_error = "The elements of the model component are damaged: " + reader.GetError();
        return false;
    }
    CUnrealModel::SComponent component;
    component.exportIndex = (Int32) modelComponentExport;
    for ( Int32 e=0; e<elementCount; ++e )
    {
        CUnrealModel::SElement element;
        CUnrealGuid guid;
        reader.ReadGuid( guid );
        element.mapBuildDataId = guid.ToString();
        reader.ReadInt32();                         // component
        element.materialPath = PathOfIndex( package, reader.ReadInt32() );
        const Int32 nodeCount = reader.ReadInt32();
        if ( reader.HasError() || nodeCount < 0 || !reader.CheckCount( (UInt64) nodeCount, 2, "element nodes" ) )
        {
            m_error = "The nodes of an element of the model component are damaged: " + reader.GetError();
            return false;
        }
        for ( Int32 n=0; n<nodeCount; ++n )
            element.nodes.push_back( reader.ReadUInt16() );
        component.elements.push_back( element );
    }
    component.componentIndex = reader.ReadInt32();
    const Int32 nodeCount = reader.ReadInt32();
    if ( reader.HasError() || nodeCount < 0 || !reader.CheckCount( (UInt64) nodeCount, 2, "component nodes" ) )
    {
        m_error = "The nodes of the model component are damaged: " + reader.GetError();
        return false;
    }
    for ( Int32 n=0; n<nodeCount; ++n )
        component.nodes.push_back( reader.ReadUInt16() );
    if ( reader.HasError() )
    {
        m_error = "The model component is cut off: " + reader.GetError();
        return false;
    }
    out = component;
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealModelReader::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUnrealModelReader::GetNotes( void ) const
{GUCEF_TRACE;

    return m_notes;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
