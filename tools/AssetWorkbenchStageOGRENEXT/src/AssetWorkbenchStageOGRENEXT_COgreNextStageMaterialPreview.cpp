/*
 *  AssetWorkbenchStageOGRENEXT: the material preview of the cook target "ogrenext"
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
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *  The interfaces of AssetWorkbenchLib name the effect classes of the Ogre 1.x line (the effect definitions are Ogre free): this
 *  translation unit reads them under that name although the module is compiled for the OgreNext line
 */
#define GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE OGRE

#include <math.h>

#include <OgreRoot.h>
#include <OgreException.h>
#include <OgreHlmsManager.h>
#include <OgreHlms.h>
#include <OgreHlmsDatablock.h>
#include <OgreHlmsPbsDatablock.h>
#include <OgreHlmsUnlitDatablock.h>
#include <OgreMesh2.h>
#include <OgreMesh.h>
#include <OgreMeshManager.h>
#include <OgreMeshManager2.h>
#include <OgreSubMesh.h>
#include <OgreHardwareBufferManager.h>
#include <OgreVertexIndexData.h>
#include <OgreResourceGroupManager.h>
#include <OgreTextureGpu.h>
#include <OgrePixelFormatGpuUtils.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_GUI_CPROPERTYROWDESCRIPTOR_H
#include "gucefGUI_CPropertyRowDescriptor.h"
#define GUCEF_GUI_CPROPERTYROWDESCRIPTOR_H
#endif /* GUCEF_GUI_CPROPERTYROWDESCRIPTOR_H ? */

#ifndef ASSETWORKBENCHLIB_CMODELVIEW_H
#include "AssetWorkbenchLib_CModelView.h"
#define ASSETWORKBENCHLIB_CMODELVIEW_H
#endif /* ASSETWORKBENCHLIB_CMODELVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_CMESHINSPECTOR_H
#include "AssetWorkbenchLib_CMeshInspector.h"
#define ASSETWORKBENCHLIB_CMESHINSPECTOR_H
#endif /* ASSETWORKBENCHLIB_CMESHINSPECTOR_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGERESOURCELOCATIONS_H
#include "AssetWorkbenchLib_CIStageResourceLocations.h"
#define ASSETWORKBENCHLIB_CISTAGERESOURCELOCATIONS_H
#endif /* ASSETWORKBENCHLIB_CISTAGERESOURCELOCATIONS_H ? */

#include "pluginglueOGRENEXT_COgreNextRenderContextScope.h"

#include "AssetWorkbenchStageOGRENEXT_COgreNextWorkbenchStage.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextWorkbenchDatablocks.h"

#include "AssetWorkbenchStageOGRENEXT_COgreNextStageMaterialPreview.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

using namespace ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const ShapeNames[] = { "Sphere", "Cube", "Plane" };

const Ogre::Real ShapeHalfSize = 50.0f;           /**< the sphere has this radius, the cube this half edge and the plane this half edge times two */
const UInt32 ShapeSphereRings = 16;
const UInt32 ShapeSphereSegments = 16;
const UInt32 ShapeMaxVertices = ( ShapeSphereRings + 1 ) * ( ShapeSphereSegments + 1 );
const UInt32 ShapeMaxIndices = 6 * ShapeSphereRings * ( ShapeSphereSegments + 1 );
const UInt32 ShapeFloatsPerVertex = 8;            /**< position, normal and one texture coordinate pair */

/**
 *  Fills the arrays with the vertices (position, normal, texture coordinates) and the 16 bit indices of the shape.
 *  The shapes are the ones of the prefab meshes of the manager of the 1.x meshes, which keep no readable copy of their buffers.
 */
void
MakeShapeGeometry( EStagePrimitive primitive, float* vertices, UInt32& vertexCount, unsigned short* indices, UInt32& indexCount )
{GUCEF_TRACE;

    vertexCount = 0;
    indexCount = 0;
    float* vertex = vertices;
    if ( STAGEPRIMITIVE_SPHERE == primitive )
    {
        const float deltaRing = Ogre::Math::PI / (float) ShapeSphereRings;
        const float deltaSegment = 2.0f * Ogre::Math::PI / (float) ShapeSphereSegments;
        unsigned short first = 0;
        for ( UInt32 ring = 0; ring <= ShapeSphereRings; ++ring )
        {
            const float r0 = ShapeHalfSize * Ogre::Math::Sin( Ogre::Radian( (float) ring * deltaRing ) );
            const float y0 = ShapeHalfSize * Ogre::Math::Cos( Ogre::Radian( (float) ring * deltaRing ) );
            for ( UInt32 segment = 0; segment <= ShapeSphereSegments; ++segment )
            {
                const float x0 = r0 * Ogre::Math::Sin( Ogre::Radian( (float) segment * deltaSegment ) );
                const float z0 = r0 * Ogre::Math::Cos( Ogre::Radian( (float) segment * deltaSegment ) );
                const Ogre::Vector3 normal = Ogre::Vector3( x0, y0, z0 ).normalisedCopy();
                *vertex++ = x0; *vertex++ = y0; *vertex++ = z0;
                *vertex++ = normal.x; *vertex++ = normal.y; *vertex++ = normal.z;
                *vertex++ = (float) segment / (float) ShapeSphereSegments;
                *vertex++ = (float) ring / (float) ShapeSphereRings;
                ++vertexCount;
                if ( ring != ShapeSphereRings )
                {
                    indices[ indexCount++ ] = (unsigned short) ( first + ShapeSphereSegments + 1 );
                    indices[ indexCount++ ] = first;
                    indices[ indexCount++ ] = (unsigned short) ( first + ShapeSphereSegments );
                    indices[ indexCount++ ] = (unsigned short) ( first + ShapeSphereSegments + 1 );
                    indices[ indexCount++ ] = (unsigned short) ( first + 1 );
                    indices[ indexCount++ ] = first;
                    ++first;
                }
            }
        }
        return;
    }

    // the plane is one face of the cube: the faces are given by their normal and the two directions that span them
    static const float faces[ 6 ][ 9 ] = {
        {  1, 0, 0,   0, 1, 0,   0, 0, 1 }, { -1, 0, 0,   0, 0, 1,   0, 1, 0 },
        {  0, 1, 0,   0, 0, 1,   1, 0, 0 }, {  0,-1, 0,   1, 0, 0,   0, 0, 1 },
        {  0, 0, 1,   1, 0, 0,   0, 1, 0 }, {  0, 0,-1,   0, 1, 0,   1, 0, 0 } };
    static const float corners[ 4 ][ 4 ] = { { -1, -1, 0, 1 }, { 1, -1, 1, 1 }, { 1, 1, 1, 0 }, { -1, 1, 0, 0 } };
    const UInt32 faceCount = STAGEPRIMITIVE_CUBE == primitive ? 6 : 1;
    const float extent = STAGEPRIMITIVE_CUBE == primitive ? ShapeHalfSize : ShapeHalfSize * 2.0f;
    for ( UInt32 face = 0; face < faceCount; ++face )
    {
        const float* f = faces[ STAGEPRIMITIVE_CUBE == primitive ? face : 4 ];
        for ( UInt32 corner = 0; corner < 4; ++corner )
        {
            for ( UInt32 axis = 0; axis < 3; ++axis )
            {
                // the plane lies in the middle, the faces of the cube lie at the half edge
                const float offset = STAGEPRIMITIVE_CUBE == primitive ? f[ axis ] * extent : 0.0f;
                *vertex++ = offset + f[ 3 + axis ] * corners[ corner ][ 0 ] * extent + f[ 6 + axis ] * corners[ corner ][ 1 ] * extent;
            }
            *vertex++ = f[ 0 ]; *vertex++ = f[ 1 ]; *vertex++ = f[ 2 ];
            *vertex++ = corners[ corner ][ 2 ]; *vertex++ = corners[ corner ][ 3 ];
            ++vertexCount;
        }
        const unsigned short base = (unsigned short) ( face * 4 );
        indices[ indexCount++ ] = base; indices[ indexCount++ ] = (unsigned short) ( base + 1 ); indices[ indexCount++ ] = (unsigned short) ( base + 2 );
        indices[ indexCount++ ] = base; indices[ indexCount++ ] = (unsigned short) ( base + 2 ); indices[ indexCount++ ] = (unsigned short) ( base + 3 );
    }
}

/** Fills a 1.x mesh with the shape: one sub mesh with shared vertices, in buffers that keep a copy in memory so that they can be read */
void
FillShapeMesh( Ogre::v1::Mesh* mesh, EStagePrimitive primitive )
{GUCEF_TRACE;

    float vertices[ ShapeMaxVertices * ShapeFloatsPerVertex ];
    unsigned short indices[ ShapeMaxIndices ];
    UInt32 vertexCount = 0, indexCount = 0;
    MakeShapeGeometry( primitive, vertices, vertexCount, indices, indexCount );

    Ogre::v1::SubMesh* subMesh = mesh->createSubMesh();
    mesh->sharedVertexData[ Ogre::VpNormal ] = OGRE_NEW Ogre::v1::VertexData( mesh->getHardwareBufferManager() );
    Ogre::v1::VertexData* vertexData = mesh->sharedVertexData[ Ogre::VpNormal ];
    vertexData->vertexCount = vertexCount;
    size_t offset = 0;
    vertexData->vertexDeclaration->addElement( 0, offset, Ogre::VET_FLOAT3, Ogre::VES_POSITION );
    offset += Ogre::v1::VertexElement::getTypeSize( Ogre::VET_FLOAT3 );
    vertexData->vertexDeclaration->addElement( 0, offset, Ogre::VET_FLOAT3, Ogre::VES_NORMAL );
    offset += Ogre::v1::VertexElement::getTypeSize( Ogre::VET_FLOAT3 );
    vertexData->vertexDeclaration->addElement( 0, offset, Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES, 0 );
    offset += Ogre::v1::VertexElement::getTypeSize( Ogre::VET_FLOAT2 );
    Ogre::v1::HardwareVertexBufferSharedPtr vertexBuffer = mesh->getHardwareBufferManager()->createVertexBuffer( offset, vertexCount, Ogre::v1::HardwareBuffer::HBU_STATIC_WRITE_ONLY, true );
    vertexData->vertexBufferBinding->setBinding( 0, vertexBuffer );
    vertexBuffer->writeData( 0, vertexBuffer->getSizeInBytes(), vertices, true );

    subMesh->useSharedVertices = true;
    Ogre::v1::HardwareIndexBufferSharedPtr indexBuffer = mesh->getHardwareBufferManager()->createIndexBuffer( Ogre::v1::HardwareIndexBuffer::IT_16BIT, indexCount, Ogre::v1::HardwareBuffer::HBU_STATIC_WRITE_ONLY, true );
    subMesh->indexData[ Ogre::VpNormal ]->indexBuffer = indexBuffer;
    subMesh->indexData[ Ogre::VpNormal ]->indexCount = indexCount;
    subMesh->indexData[ Ogre::VpNormal ]->indexStart = 0;
    indexBuffer->writeData( 0, indexBuffer->getSizeInBytes(), indices, true );

    const float extent = STAGEPRIMITIVE_PLANE == primitive ? ShapeHalfSize * 2.0f : ShapeHalfSize;
    const float extentZ = STAGEPRIMITIVE_PLANE == primitive ? 0.0f : extent;
    mesh->_setBounds( Ogre::AxisAlignedBox( -extent, -extent, -extentZ, extent, extent, extentZ ), false );
    mesh->_setBoundingSphereRadius( STAGEPRIMITIVE_PLANE == primitive ? extent * 1.4143f : ( STAGEPRIMITIVE_CUBE == primitive ? extent * 1.7321f : extent ) );
    mesh->prepareForShadowMapping( true );
}

/** The texture slots of a physically based datablock that the inspector lists: the slot and its name, at the same index */
const Ogre::PbsTextureTypes PbsSlotTypes[] = {
    Ogre::PBSM_DIFFUSE, Ogre::PBSM_NORMAL, Ogre::PBSM_SPECULAR, Ogre::PBSM_ROUGHNESS, Ogre::PBSM_DETAIL_WEIGHT,
    Ogre::PBSM_DETAIL0, Ogre::PBSM_DETAIL1, Ogre::PBSM_DETAIL2, Ogre::PBSM_DETAIL3,
    Ogre::PBSM_DETAIL0_NM, Ogre::PBSM_DETAIL1_NM, Ogre::PBSM_DETAIL2_NM, Ogre::PBSM_DETAIL3_NM, Ogre::PBSM_EMISSIVE
};

const char* const PbsSlotNames[] = {
    "Diffuse", "Normal", "SpecularOrMetallic", "Roughness", "DetailWeight",
    "Detail0", "Detail1", "Detail2", "Detail3",
    "Detail0Normal", "Detail1Normal", "Detail2Normal", "Detail3Normal", "Emissive"
};

const UInt32 PbsSlotCount = (UInt32) ( sizeof( PbsSlotTypes ) / sizeof( PbsSlotTypes[ 0 ] ) );

/** The colour of a datablock as text of four numbers from 0 to 255; values above one are shown as one */
CORE::CString
ColourText( const Ogre::Vector3& colour )
{
    UInt32 channels[ 3 ];
    for ( UInt32 i=0; i<3; ++i )
    {
        const Float32 value = colour[ i ] < 0.0f ? 0.0f : ( colour[ i ] > 1.0f ? 1.0f : colour[ i ] );
        channels[ i ] = (UInt32) ( value * 255.0f + 0.5f );
    }
    return CORE::UInt32ToString( channels[ 0 ] ) + "," + CORE::UInt32ToString( channels[ 1 ] ) + "," + CORE::UInt32ToString( channels[ 2 ] ) + ",255";
}

bool
ParseColour( const CORE::CString& text, Ogre::Vector3& colour )
{
    GUI::CColour parsed;
    if ( !GUI::CColour::FromString( text, parsed ) )
        return false;
    colour = Ogre::Vector3( (Float32) parsed.r / 255.0f, (Float32) parsed.g / 255.0f, (Float32) parsed.b / 255.0f );
    return true;
}

const char*
WorkflowName( Ogre::HlmsPbsDatablock::Workflows workflow )
{
    switch ( workflow )
    {
        case Ogre::HlmsPbsDatablock::SpecularWorkflow:              return "Specular";
        case Ogre::HlmsPbsDatablock::SpecularAsFresnelWorkflow:     return "SpecularAsFresnel";
        case Ogre::HlmsPbsDatablock::MetallicWorkflow:              return "Metallic";
        default:                                                    return "Unknown";
    }
}

const char*
TransparencyModeName( Ogre::HlmsPbsDatablock::TransparencyModes mode )
{
    switch ( mode )
    {
        case Ogre::HlmsPbsDatablock::None:          return "None";
        case Ogre::HlmsPbsDatablock::Transparent:   return "Transparent";
        case Ogre::HlmsPbsDatablock::Fade:          return "Fade";
        default:                                    return "Refractive";
    }
}

/** The number with at most three decimals */
CORE::CString
Number( Float64 value )
{
    return GUI::CPropertyRowDescriptor::NumberToText( floor( value * 1000.0 + 0.5 ) / 1000.0, -1 );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString COgreNextStageMaterialPreview::AdjustmentKind = "ogrenext-hlms";

/*-------------------------------------------------------------------------*/

COgreNextStageMaterialPreview::COgreNextStageMaterialPreview( COgreNextWorkbenchStage& stage )
    : CIStageMaterialPreview()
    , m_stage( stage )
    , m_preview( GUCEF_NEW CModelView( stage ) )
    , m_materialNames()
    , m_selectedMaterial()
    , m_groupName()
    , m_fileGroup()
    , m_shapeMeshName()
    , m_shapeSourceGroup()
    , m_primitive( STAGEPRIMITIVE_SPHERE )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextStageMaterialPreview::~COgreNextStageMaterialPreview()
{GUCEF_TRACE;

    Clear();
    GUCEF_DELETE m_preview;
    m_preview = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageMaterialPreview::ReadDatablockNames( const CORE::CString& json, CORE::CString::StringVector& names )
{GUCEF_TRACE;

    names.clear();
    const char* text = json.C_String();
    const UInt32 size = json.ByteSize() > 0 ? json.ByteSize() - 1 : 0;
    UInt32 depth = 0;
    bool sawObject = false;
    bool sectionIsDatablocks = false;
    UInt32 i = 0;
    while ( i < size )
    {
        const char c = text[ i ];
        if ( '{' == c || '[' == c )
        {
            if ( 0 == depth && '{' != c )
                return false;
            sawObject = sawObject || 0 == depth;
            ++depth;
            ++i;
            continue;
        }
        if ( '}' == c || ']' == c )
        {
            if ( 0 == depth )
                return false;
            --depth;
            ++i;
            continue;
        }
        if ( '"' != c )
        {
            ++i;
            continue;
        }

        // a string: a key when a colon follows
        CORE::CString value;
        ++i;
        while ( i < size && '"' != text[ i ] )
        {
            if ( '\\' == text[ i ] && i + 1 < size )
                ++i;
            value += text[ i ];
            ++i;
        }
        ++i;
        UInt32 after = i;
        while ( after < size && ( ' ' == text[ after ] || '\t' == text[ after ] || '\r' == text[ after ] || '\n' == text[ after ] ) )
            ++after;
        if ( after >= size || ':' != text[ after ] )
            continue;
        if ( 1 == depth )
            sectionIsDatablocks = "samplers" != value && "macroblocks" != value && "blendblocks" != value;
        else
        if ( 2 == depth && sectionIsDatablocks )
            names.push_back( value );
    }
    return sawObject && 0 == depth;
}

/*-------------------------------------------------------------------------*/

CModelView&
COgreNextStageMaterialPreview::GetModelView( void )
{GUCEF_TRACE;

    return *m_preview;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageMaterialPreview::SetTransform( const MATH::CTTransform3D< Float32 >& transform )
{GUCEF_TRACE;

    m_preview->GetStageModel().SetTransform( transform );
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageMaterialPreview::SetVisible( bool visible )
{GUCEF_TRACE;

    m_preview->GetStageModel().SetVisible( visible );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageMaterialPreview::GetWorldBounds( GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds ) const
{GUCEF_TRACE;

    bounds = GEOMETRY::CTAxisAlignedBox3D< Float32 >();
    return m_preview->IsLoaded() && m_preview->GetStageModel().GetWorldBounds( bounds );
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageMaterialPreview::DropFileGroup( void )
{GUCEF_TRACE;

    if ( !m_fileGroup.IsNULLOrEmpty() )
    {
        m_stage.GetResourceLocations().RemoveGroup( m_fileGroup );
        m_fileGroup.Clear();
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageMaterialPreview::Unshow( void )
{GUCEF_TRACE;

    m_preview->Unload();
    if ( !m_shapeMeshName.IsNULLOrEmpty() || !m_shapeSourceGroup.IsNULLOrEmpty() )
    {
        if ( GUCEF_NULL != Ogre::Root::getSingletonPtr() )
        {
            try
            {
                PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;
                Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().getByName( m_shapeMeshName.STL_String(), Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME );
                if ( mesh )
                    Ogre::MeshManager::getSingleton().remove( mesh );
                if ( !m_shapeSourceGroup.IsNULLOrEmpty() && Ogre::ResourceGroupManager::getSingleton().resourceGroupExists( m_shapeSourceGroup.STL_String() ) )
                    Ogre::ResourceGroupManager::getSingleton().destroyResourceGroup( m_shapeSourceGroup.STL_String() );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageMaterialPreview: The mesh of the shape cannot be removed: " << e.getDescription() );
            }
        }
        m_shapeMeshName.Clear();
        m_shapeSourceGroup.Clear();
    }
    m_materialNames.clear();
    m_selectedMaterial.Clear();
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageMaterialPreview::Clear( void )
{GUCEF_TRACE;

    Unshow();
    DropFileGroup();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageMaterialPreview::ShowFile( const CORE::CString& vfsPath, EStagePrimitive primitive )
{GUCEF_TRACE;

    const CORE::CString path = vfsPath.ReplaceChar( '\\', '/' );
    const Int32 slash = path.HasChar( '/', false );
    if ( slash <= 0 || (UInt32) slash + 1 >= path.Length() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageMaterialPreview: The path " << vfsPath << " names no file in a folder" );
        return false;
    }
    const CORE::CString folder = path.SubstrToIndex( (UInt32) slash, true );
    const CORE::CString fileName = path.CutChars( (UInt32) slash + 1, true );

    Clear();
    CIStageResourceLocations& locations = m_stage.GetResourceLocations();
    const CORE::CString group = "AssetWorkbench/MaterialFile" + CORE::PointerToString( this );
    locations.RemoveGroup( group );
    if ( !locations.AddLocation( group, folder, false ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageMaterialPreview: The folder " << folder << " cannot be a place of a resource group" );
        locations.RemoveGroup( group );
        return false;
    }
    m_fileGroup = group;
    CORE::CString::StringVector names;
    if ( !ShowScript( group, fileName, primitive, names ) )
    {
        DropFileGroup();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageMaterialPreview::ShowScript( const CORE::CString& groupName, const CORE::CString& scriptName, EStagePrimitive primitive, CORE::CString::StringVector& materialNames )
{GUCEF_TRACE;

    Unshow();
    materialNames.clear();
    m_primitive = primitive;
    if ( !scriptName.Lowercase().EndsWith( ".material.json" ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageMaterialPreview: The script " << scriptName << " is no .material.json file: the cook target ogrenext reads no other material scripts" );
        return false;
    }
    CIStageResourceLocations& locations = m_stage.GetResourceLocations();
    CORE::CDynamicBuffer content;
    if ( !locations.Open( groupName, scriptName, content ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageMaterialPreview: The script " << scriptName << " cannot be read from the group " << groupName );
        return false;
    }
    CORE::CString text;
    text.Set( static_cast< const char* >( content.GetConstBufferPtr() ), content.GetDataSize() );
    if ( !ReadDatablockNames( text, m_materialNames ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageMaterialPreview: The script " << scriptName << " is no JSON object" );
        m_materialNames.clear();
        return false;
    }
    // the datablocks must exist before one is shown: the scripts of the folder are read into the HLMS, once
    locations.LoadMaterialScriptsNear( groupName, scriptName );
    m_groupName = groupName;
    materialNames = m_materialNames;
    if ( m_materialNames.empty() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageMaterialPreview: The script " << scriptName << " defines no datablock" );
        return false;
    }
    return Show( groupName, m_materialNames[ 0 ], primitive );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageMaterialPreview::ShowShape( void )
{GUCEF_TRACE;

    if ( !m_stage.IsInitialized() || GUCEF_NULL == Ogre::Root::getSingletonPtr() )
        return false;
    const CORE::CString meshName = "AssetWorkbench/MaterialPreview/" + CORE::PointerToString( this ) + "/" + ShapeNames[ m_primitive ];
    const Ogre::String& group = Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME;
    try
    {
        PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;
        // the shapes are made as meshes of the 1.x mesh format and imported into a mesh of their own
        // the 1.x mesh stays until the shape is unshown: the import of the shape reads it when the shape is loaded
        const Ogre::String sourceGroup = ( "AssetWorkbench/MaterialPreviewSource/" + CORE::PointerToString( this ) ).STL_String();
        Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
        if ( !groups.resourceGroupExists( sourceGroup ) )
            groups.createResourceGroup( sourceGroup );
        m_shapeSourceGroup = sourceGroup;
        Ogre::v1::MeshManager& meshesV1 = Ogre::v1::MeshManager::getSingleton();
        Ogre::v1::MeshPtr prefab = Ogre::static_pointer_cast< Ogre::v1::Mesh >( meshesV1.createOrRetrieve( ShapeNames[ m_primitive ], sourceGroup, true, GUCEF_NULL, GUCEF_NULL,
                                                  Ogre::v1::HardwareBuffer::HBU_STATIC_WRITE_ONLY, Ogre::v1::HardwareBuffer::HBU_STATIC_WRITE_ONLY, true, true ).first );
        if ( !prefab )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageMaterialPreview: The mesh of the shape " << ShapeNames[ m_primitive ] << " cannot be made" );
            return false;
        }
        FillShapeMesh( prefab.get(), m_primitive );
        Ogre::MeshPtr stale = Ogre::MeshManager::getSingleton().getByName( meshName.STL_String(), group );
        if ( stale )
            Ogre::MeshManager::getSingleton().remove( stale );
        Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().createByImportingV1( meshName.STL_String(), group, prefab.get(), false, false, false );
        // with copies of the buffers in memory: the inspection reads the geometry from them
        mesh->setVertexBufferPolicy( Ogre::BT_IMMUTABLE, true );
        mesh->setIndexBufferPolicy( Ogre::BT_IMMUTABLE, true );
        m_shapeMeshName = meshName;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageMaterialPreview: The shape cannot be made: " << e.getDescription() );
        return false;
    }
    if ( !m_preview->LoadMesh( group, meshName ) )
    {
        Unshow();
        return false;
    }
    if ( !m_selectedMaterial.IsNULLOrEmpty() )
        m_preview->SetSubMeshMaterial( 0, m_selectedMaterial, m_groupName );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageMaterialPreview::Show( const CORE::CString& groupName, const CORE::CString& materialName, EStagePrimitive primitive )
{GUCEF_TRACE;

    if ( (Int32) primitive < 0 || (Int32) primitive >= (Int32) STAGEPRIMITIVE_COUNT )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageMaterialPreview: There is no shape with the number " << (Int32) primitive );
        return false;
    }
    if ( GUCEF_NULL == COgreNextWorkbenchDatablocks::Find( materialName ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStageMaterialPreview: There is no datablock " << materialName );
        return false;
    }
    // the shape of the datablock that was shown goes before the next one comes
    const CORE::CString::StringVector names = m_materialNames;
    Unshow();
    m_materialNames = names;
    m_primitive = primitive;
    m_selectedMaterial = materialName;
    m_groupName = groupName;
    if ( m_materialNames.empty() )
        m_materialNames.push_back( materialName );
    return ShowShape();
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextStageMaterialPreview::GetAdjustmentKind( void ) const
{GUCEF_TRACE;

    return AdjustmentKind;
}

/*-------------------------------------------------------------------------*/

Ogre::HlmsPbsDatablock*
COgreNextStageMaterialPreview::GetPbsDatablock( void ) const
{GUCEF_TRACE;

    if ( m_selectedMaterial.IsNULLOrEmpty() )
        return GUCEF_NULL;
    return dynamic_cast< Ogre::HlmsPbsDatablock* >( COgreNextWorkbenchDatablocks::Find( m_selectedMaterial ) );
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageMaterialPreview::WriteInspectorData( CORE::CDataNode& root ) const
{GUCEF_TRACE;

    root.SetName( "Material" );
    root.SetAttribute( "Name", m_selectedMaterial );
    Ogre::HlmsDatablock* datablock = m_selectedMaterial.IsNULLOrEmpty() ? GUCEF_NULL : COgreNextWorkbenchDatablocks::Find( m_selectedMaterial );
    if ( GUCEF_NULL == datablock )
        return;

    Ogre::HlmsPbsDatablock* pbs = dynamic_cast< Ogre::HlmsPbsDatablock* >( datablock );
    CORE::CDataNode* general = root.AddChild( "General" );
    general->SetAttribute( "Group", m_groupName );
    general->SetAttribute( "Hlms", GUCEF_NULL != pbs ? "pbs" : ( GUCEF_NULL != dynamic_cast< Ogre::HlmsUnlitDatablock* >( datablock ) ? "unlit" : "other" ) );
    general->SetAttribute( "Shape", ShapeNames[ (UInt32) m_primitive < (UInt32) STAGEPRIMITIVE_COUNT ? (UInt32) m_primitive : 0 ] );
    if ( m_materialNames.size() > 1 )
    {
        CORE::CString all;
        for ( size_t i=0; i<m_materialNames.size(); ++i )
            all += ( 0 == i ? "" : ", " ) + m_materialNames[ i ];
        general->SetAttribute( "InScript", all );
    }
    if ( GUCEF_NULL == pbs )
        return;

    CORE::CDataNode* parameters = root.AddChild( "Pbs" );
    const Ogre::HlmsPbsDatablock::Workflows workflow = pbs->getWorkflow();
    parameters->SetAttribute( "Workflow", WorkflowName( workflow ) );
    parameters->SetAttribute( "Diffuse", ColourText( pbs->getDiffuse() ) );
    if ( Ogre::HlmsPbsDatablock::MetallicWorkflow == workflow )
        parameters->SetAttribute( "Metalness", Number( pbs->getMetalness() ) );
    else
        parameters->SetAttribute( "Specular", ColourText( pbs->getSpecular() ) );
    parameters->SetAttribute( "Roughness", Number( pbs->getRoughness() ) );
    const Ogre::Vector3 fresnel = pbs->getFresnel();
    parameters->SetAttribute( "Fresnel", Number( fresnel.x ) + ", " + Number( fresnel.y ) + ", " + Number( fresnel.z ) );
    parameters->SetAttribute( "Emissive", ColourText( pbs->getEmissive() ) );
    parameters->SetAttribute( "Transparency", Number( pbs->getTransparency() ) );
    parameters->SetAttribute( "TransparencyMode", TransparencyModeName( pbs->getTransparencyMode() ) );
    parameters->SetAttribute( "NormalMapWeight", Number( pbs->getNormalMapWeight() ) );
    parameters->SetAttribute( "TwoSided", pbs->getTwoSidedLighting() ? "true" : "false" );
    parameters->SetAttribute( "Culling", Ogre::CULL_NONE == pbs->getMacroblock()->mCullMode ? "None" : ( Ogre::CULL_CLOCKWISE == pbs->getMacroblock()->mCullMode ? "Clockwise" : "Anticlockwise" ) );

    CORE::CDataNode* textures = root.AddChild( "Textures" );
    for ( UInt32 s=0; s<PbsSlotCount; ++s )
    {
        Ogre::TextureGpu* texture = pbs->getTexture( (Ogre::uint8) PbsSlotTypes[ s ] );
        if ( GUCEF_NULL == texture )
            continue;
        CORE::CDataNode* slot = textures->AddChild( PbsSlotNames[ s ] );
        slot->SetAttribute( "Texture", CORE::CString( texture->getNameStr().c_str() ) );
        slot->SetAttribute( "Size", CORE::UInt32ToString( texture->getWidth() ) + " x " + CORE::UInt32ToString( texture->getHeight() ) );
        slot->SetAttribute( "Format", CORE::CString( Ogre::PixelFormatGpuUtils::toString( texture->getPixelFormat() ) ) );
        slot->SetAttribute( "Memory", CMeshInspector::FormatByteCount( texture->getSizeBytes() ) );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextStageMaterialPreview::GetInspectorDescriptors( GUI::CPropertyInspectorForm::TDescriptorMap& descriptors ) const
{GUCEF_TRACE;

    descriptors.clear();
    descriptors[ "Pbs@Diffuse" ] = GUI::CPropertyRowDescriptor::Colour();
    descriptors[ "Pbs@Specular" ] = GUI::CPropertyRowDescriptor::Colour();
    descriptors[ "Pbs@Emissive" ] = GUI::CPropertyRowDescriptor::Colour();
    descriptors[ "Pbs@Roughness" ] = GUI::CPropertyRowDescriptor::NumberInRange( 0.02, 1.0, 2 );
    descriptors[ "Pbs@Metalness" ] = GUI::CPropertyRowDescriptor::NumberInRange( 0.0, 1.0, 2 );
    descriptors[ "Pbs@Transparency" ] = GUI::CPropertyRowDescriptor::NumberInRange( 0.0, 1.0, 2 );
    descriptors[ "Pbs@NormalMapWeight" ] = GUI::CPropertyRowDescriptor::NumberInRange( 0.0, 1.0, 2 );
    descriptors[ "Pbs@TwoSided" ] = GUI::CPropertyRowDescriptor::Boolean();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStageMaterialPreview::ApplyProperty( const CORE::CString& path, const CORE::CString& value )
{GUCEF_TRACE;

    Ogre::HlmsPbsDatablock* pbs = GetPbsDatablock();
    if ( GUCEF_NULL == pbs )
        return false;
    Ogre::Vector3 colour;
    bool applied = true;
    try
    {
        PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;
        if ( "Pbs@Diffuse" == path && ParseColour( value, colour ) )
            pbs->setDiffuse( colour );
        else
        if ( "Pbs@Specular" == path && ParseColour( value, colour ) )
            pbs->setSpecular( colour );
        else
        if ( "Pbs@Emissive" == path && ParseColour( value, colour ) )
            pbs->setEmissive( colour );
        else
        if ( "Pbs@Roughness" == path )
            pbs->setRoughness( CORE::StringToFloat( value, pbs->getRoughness() ) );
        else
        if ( "Pbs@Metalness" == path )
            pbs->setMetalness( CORE::StringToFloat( value, pbs->getMetalness() ) );
        else
        if ( "Pbs@Transparency" == path )
        {
            // the value 1 is opaque; the mode of the datablock stays, or is the realistic one for a datablock that had none
            const Float32 transparency = CORE::StringToFloat( value, pbs->getTransparency() );
            const Ogre::HlmsPbsDatablock::TransparencyModes mode = Ogre::HlmsPbsDatablock::None == pbs->getTransparencyMode() ? Ogre::HlmsPbsDatablock::Transparent : pbs->getTransparencyMode();
            pbs->setTransparency( transparency, mode, pbs->getUseAlphaFromTextures() );
        }
        else
        if ( "Pbs@NormalMapWeight" == path )
            pbs->setNormalMapWeight( CORE::StringToFloat( value, pbs->getNormalMapWeight() ) );
        else
        if ( "Pbs@TwoSided" == path )
            pbs->setTwoSidedLighting( CORE::StringToBool( value, false ) );
        else
            applied = false;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStageMaterialPreview: The property " << path << " cannot be set: " << e.getDescription() );
        return false;
    }
    if ( applied )
        m_stage.MarkDirty();
    return applied;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
