/*
 *  pluginglueOGRE: One spatial cell of an instance batch drawn with hardware instancing: one draw call per submesh for all instances of the cell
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
#include <algorithm>
#include <limits>

#include "OgreRoot.h"
#include "OgreRenderSystem.h"
#include "OgreRenderSystemCapabilities.h"
#include "OgreCamera.h"
#include "OgreControllerManager.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreSubMesh.h"
#include "OgreRenderQueue.h"
#include "OgreRenderOperation.h"
#include "OgreHardwareBufferManager.h"
#include "OgreVertexIndexData.h"
#include "OgreLodStrategy.h"
#include "OgreMaterial.h"
#include "OgreMatrix4.h"
#include "OgrePixelCountLodStrategy.h"
#include "OgreVector.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CINSTANCECELLPARTITION_H
#include "pluginglueOGRE_CInstanceCellPartition.h"
#define GUCEF_PLUGINGLUE_OGRE_CINSTANCECELLPARTITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CINSTANCECELLPARTITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#include "pluginglueOGRE_COgreGlobal.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CWINDSETTINGS_H
#include "pluginglueOGRE_CWindSettings.h"
#define GUCEF_PLUGINGLUE_OGRE_CWINDSETTINGS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CWINDSETTINGS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKINNINGLAYOUT_H
#include "pluginglueOGRE_CSkinningLayout.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKINNINGLAYOUT_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKINNINGLAYOUT_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H
#include "pluginglueOGRE_CTransformSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H ? */

#include "pluginglueOGRE_CInstancedCellRenderable.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CInstancedCellRenderable::MaxMeshTexCoordSets;
const UInt32 CInstancedCellRenderable::MaxTexCoord;
const UInt32 CInstancedCellRenderable::NoPaletteBase;
const Float32 CInstancedCellRenderable::DefaultLodDitherBand = 0.1f;
const Float32 CInstancedCellRenderable::DefaultLevelMeshDitherBand = 0.8f;
const UInt32 CInstancedCellRenderable::NoShadowLevel;

namespace {

const UInt32 MatrixFloats = 12;             /**< three float4 rows per instance */

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The drawing of one submesh at one level of detail: what Ogre puts in the render queue */
class CInstancedCellRenderable::CPart : public Ogre::Renderable
{
    public:

    CPart( CInstancedCellRenderable& owner, const Ogre::MaterialPtr& material, Ogre::VertexData* vertexData,
           Ogre::IndexData* indexData, Ogre::RenderOperation::OperationType type, UInt32 subMesh, UInt32 lod )
        : Ogre::Renderable()
        , m_owner( owner )
        , m_material( material )
        , m_operation()
        , m_subMesh( subMesh )
        , m_lod( lod )
    {GUCEF_TRACE;

        m_operation.vertexData = vertexData;
        m_operation.indexData = indexData;
        m_operation.useIndexes = GUCEF_NULL != indexData && indexData->indexCount > 0;
        m_operation.operationType = type;
        m_operation.numberOfInstances = 0;
        m_operation.srcRenderable = this;
    }

    virtual ~CPart() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

    }

    const Ogre::MaterialPtr& getMaterial( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return m_material;
    }

    void SetMaterial( const Ogre::MaterialPtr& material )
    {GUCEF_TRACE;

        m_material = material;
    }

    void SetInstanceCount( UInt32 count )
    {GUCEF_TRACE;

        m_operation.numberOfInstances = count;
    }

    UInt32 GetSubMesh( void ) const
    {GUCEF_TRACE;

        return m_subMesh;
    }

    UInt32 GetLod( void ) const
    {GUCEF_TRACE;

        return m_lod;
    }

    void getRenderOperation( Ogre::RenderOperation& op ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        op = m_operation;
    }

    /** The instance matrices are world matrices */
    void getWorldTransforms( Ogre::Matrix4* xform ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        *xform = Ogre::Matrix4::IDENTITY;
    }

    Ogre::Real getSquaredViewDepth( const Ogre::Camera* camera ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const Ogre::Node* node = m_owner.getParentNode();
        return GUCEF_NULL == node ? 0.0f : node->getSquaredViewDepth( camera->getLodCamera() );
    }

    const Ogre::LightList& getLights( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return m_owner.queryLights();
    }

    bool getCastsShadows( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return m_owner.getCastShadows();
    }

    private:

    CPart( const CPart& src );
    CPart& operator=( const CPart& src );

    CInstancedCellRenderable& m_owner;
    Ogre::MaterialPtr m_material;
    Ogre::RenderOperation m_operation;
    UInt32 m_subMesh;
    UInt32 m_lod;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Declares the instance matrix and 'attributes' float4 on the buffer binding 'source' of 'data', replacing what that source had */
void
DeclareInstanceElements( Ogre::VertexData& data, unsigned short source, UInt32 texCoord, UInt32 attributes )
{GUCEF_TRACE;

    Ogre::VertexDeclaration& declaration = *data.vertexDeclaration;
    for ( size_t i=declaration.getElementCount(); i>0; --i )
    {
        if ( declaration.getElement( (unsigned short) ( i - 1 ) )->getSource() == source )
            declaration.removeElement( (unsigned short) ( i - 1 ) );
    }
    size_t offset = 0;
    for ( UInt32 i=0; i<3+attributes; ++i )
    {
        declaration.addElement( source, offset, Ogre::VET_FLOAT4, Ogre::VES_TEXTURE_COORDINATES, (unsigned short) ( texCoord + i ) );
        offset += 4 * sizeof( Float32 );
    }
    if ( data.vertexBufferBinding->isBufferBound( source ) )
        data.vertexBufferBinding->unsetBinding( source );
}

/**
 *  A copy of vertex data that shares the buffers of the original and has the instance data on a further binding. The blend
 *  data of Ogre's own skinning is not drawn (removed); the blend data of the layout of GUCEF_Skinning is kept, the shader
 *  reads it.
 */
Ogre::VertexData*
MakeInstancedVertexData( const Ogre::VertexData& original, bool removeBlendData, UInt32 texCoord, unsigned short& source )
{GUCEF_TRACE;

    const bool isGucefSkinned = CSkinningLayout::HasLayout( *original.vertexDeclaration );
    Ogre::VertexData* data = ( removeBlendData && !isGucefSkinned ) ? original._cloneRemovingBlendData() : original.clone( false );
    source = (unsigned short) ( data->vertexDeclaration->getMaxSource() + 1 );
    DeclareInstanceElements( *data, source, texCoord, 0 );
    return data;
}

/** The distance from a point to a box (0 inside) and to its farthest corner */
void
GetBoxDistances( const Ogre::AxisAlignedBox& box, const Ogre::Vector3& point, Float32& nearest, Float32& farthest )
{GUCEF_TRACE;

    const Ogre::Vector3& minimum = box.getMinimum();
    const Ogre::Vector3& maximum = box.getMaximum();
    Float32 inside = 0.0f, outside = 0.0f;
    for ( UInt32 a=0; a<3; ++a )
    {
        const Float32 below = minimum[ a ] - point[ a ];
        const Float32 above = point[ a ] - maximum[ a ];
        const Float32 gap = std::max( 0.0f, std::max( below, above ) );
        const Float32 farAxis = std::max( fabsf( point[ a ] - minimum[ a ] ), fabsf( point[ a ] - maximum[ a ] ) );
        inside += gap * gap;
        outside += farAxis * farAxis;
    }
    nearest = sqrtf( inside );
    farthest = sqrtf( outside );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Ogre::String&
CInstancedCellRenderable::GetTypeName( void )
{GUCEF_TRACE;

    static const Ogre::String typeName( "GucefInstancedCell" );
    return typeName;
}

/*-------------------------------------------------------------------------*/

bool
CInstancedCellRenderable::GetInstanceTexCoord( const Ogre::Mesh& mesh, UInt32& texCoord )
{GUCEF_TRACE;

    // index 0 stands for 'not instanced' in the shader stage
    UInt32 first = 1;
    if ( GUCEF_NULL != mesh.sharedVertexData )
        first = std::max< UInt32 >( first, mesh.sharedVertexData->vertexDeclaration->getNextFreeTextureCoordinate() );
    for ( size_t i=0; i<mesh.getNumSubMeshes(); ++i )
    {
        const Ogre::SubMesh* subMesh = mesh.getSubMesh( i );
        if ( subMesh->useSharedVertices || GUCEF_NULL == subMesh->vertexData )
            continue;
        const UInt32 next = subMesh->vertexData->vertexDeclaration->getNextFreeTextureCoordinate();
        if ( next > first )
            first = next;
    }
    // the levels that are meshes of their own are drawn with the same instance vertex
    for ( unsigned short lod=1; lod<mesh.getNumLodLevels(); ++lod )
    {
        const Ogre::MeshLodUsage& usage = mesh.getLodLevel( lod );
        UInt32 ofLevel = 0;
        if ( !usage.manualName.empty() && usage.manualMesh && usage.manualMesh.get() != &mesh )
        {
            GetInstanceTexCoord( *usage.manualMesh, ofLevel );
            first = std::max( first, ofLevel );
        }
    }
    texCoord = first;
    return first <= MaxMeshTexCoordSets;
}

/*-------------------------------------------------------------------------*/

CInstancedCellRenderable::CInstancedCellRenderable( const Ogre::String& name )
    : Ogre::MovableObject( name )
    , m_mesh()
    , m_vertexData()
    , m_vertexDataLod()
    , m_instanceSource()
    , m_lodBuffers()
    , m_lodCapacity()
    , m_lodInstances()
    , m_isLodWritten()
    , m_parts()
    , m_partsPerLod()
    , m_shadowParts()
    , m_shadowLevel( NoShadowLevel )
    , m_sway( 0.0f )
    , m_impostorLevel( 0 )
    , m_lodValues()
    , m_localRows()
    , m_worldRows()
    , m_attributeNames()
    , m_attributeValues()
    , m_isWorldKnown( false )
    , m_instanceTexCoord( 0 )
    , m_isSkinned( false )
    , m_instanceCount( 0 )
    , m_lodCount( 1 )
    , m_lod( 0 )
    , m_isLodPerInstance( false )
    , m_lodDitherBand( 0.0f )
    , m_binFactor( 0.0f )
    , m_isBinned( false )
    , m_binCount( 0 )
    , m_bufferWriteCount( 0 )
    , m_inRange( true )
    , m_visibleFrom( 0.0f )
    , m_visibleTo( 0.0f )
    , m_meshRadius( 0.0f )
    , m_lodFactor( 0.0f )
    , m_bounds()
    , m_radius( 0.0f )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<12; ++i )
        m_lastWorld[ i ] = 0.0f;
    for ( UInt32 i=0; i<3; ++i )
        m_binCamera[ i ] = 0.0f;
    m_bounds.setNull();
}

/*-------------------------------------------------------------------------*/

CInstancedCellRenderable::~CInstancedCellRenderable()
{GUCEF_TRACE;

    for ( size_t i=0; i<m_parts.size(); ++i )
        GUCEF_DELETE m_parts[ i ];
    m_parts.clear();
    for ( size_t i=0; i<m_shadowParts.size(); ++i )
        GUCEF_DELETE m_shadowParts[ i ];
    m_shadowParts.clear();
    for ( size_t i=0; i<m_vertexData.size(); ++i )
        OGRE_DELETE m_vertexData[ i ];
    m_vertexData.clear();
}

/*-------------------------------------------------------------------------*/

void
CInstancedCellRenderable::AddLevel( Ogre::Mesh& mesh, const TMaterialVector& materials, UInt32 faces, UInt32 slot, TPartVector& parts )
{GUCEF_TRACE;

    const bool removeBlendData = mesh.hasSkeleton();
    Ogre::VertexData* shared = GUCEF_NULL;
    if ( GUCEF_NULL != mesh.sharedVertexData )
    {
        unsigned short source = 0;
        shared = MakeInstancedVertexData( *mesh.sharedVertexData, removeBlendData, m_instanceTexCoord, source );
        m_vertexData.push_back( shared );
        m_vertexDataLod.push_back( slot );
        m_instanceSource.push_back( source );
    }
    for ( size_t s=0; s<mesh.getNumSubMeshes(); ++s )
    {
        Ogre::SubMesh* subMesh = mesh.getSubMesh( s );
        Ogre::VertexData* data = shared;
        if ( !subMesh->useSharedVertices )
        {
            unsigned short source = 0;
            data = MakeInstancedVertexData( *subMesh->vertexData, removeBlendData, m_instanceTexCoord, source );
            m_vertexData.push_back( data );
            m_vertexDataLod.push_back( slot );
            m_instanceSource.push_back( source );
        }
        Ogre::IndexData* indexData = 0 == faces ? subMesh->indexData : subMesh->mLodFaceList[ faces - 1 ];
        materials[ s ]->load();
        parts.push_back( GUCEF_NEW CPart( *this, materials[ s ], data, indexData, subMesh->operationType, (UInt32) s, slot ) );
    }
}

/*-------------------------------------------------------------------------*/

bool
CInstancedCellRenderable::Initialize( const Ogre::MeshPtr& mesh, const TMaterialVector& materials, const Float32 rowsOfMesh[ 12 ],
                                      const Float32* instanceRows, UInt32 instanceCount, const Float32 boundsMin[ 3 ], const Float32 boundsMax[ 3 ],
                                      Float32 visibleFrom, Float32 visibleTo, CORE::CString& problem )
{GUCEF_TRACE;

    return Initialize( mesh, materials, TMaterialVectorVector(), NoShadowLevel, rowsOfMesh, instanceRows, instanceCount, boundsMin, boundsMax, visibleFrom, visibleTo, problem );
}

/*-------------------------------------------------------------------------*/

bool
CInstancedCellRenderable::Initialize( const Ogre::MeshPtr& mesh, const TMaterialVector& materials, const TMaterialVectorVector& materialsOfLevels, UInt32 shadowLevel,
                                      const Float32 rowsOfMesh[ 12 ], const Float32* instanceRows, UInt32 instanceCount, const Float32 boundsMin[ 3 ],
                                      const Float32 boundsMax[ 3 ], Float32 visibleFrom, Float32 visibleTo, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_parts.empty() )
    {
        problem = "the object is set up already";
        return false;
    }
    if ( !mesh || 0 == mesh->getNumSubMeshes() || materials.size() < mesh->getNumSubMeshes() )
    {
        problem = "the mesh has no submeshes or there is not a material for each";
        return false;
    }
    if ( 0 == instanceCount || GUCEF_NULL == instanceRows )
    {
        problem = "there are no instances";
        return false;
    }
    Ogre::RenderSystem* renderSystem = Ogre::Root::getSingleton().getRenderSystem();
    if ( GUCEF_NULL == renderSystem || !renderSystem->getCapabilities()->hasCapability( Ogre::RSC_VERTEX_BUFFER_INSTANCE_DATA ) )
    {
        problem = "the render system cannot draw instances from a vertex buffer";
        return false;
    }
    UInt32 texCoord = 0;
    if ( !GetInstanceTexCoord( *mesh, texCoord ) )
    {
        problem = "the mesh " + CORE::CString( mesh->getName().c_str() ) + " uses too many texture coordinate sets to have the instance matrix beside them";
        return false;
    }
    for ( size_t s=0; s<mesh->getNumSubMeshes(); ++s )
    {
        if ( !materials[ s ] )
        {
            problem = "a submesh of the mesh " + CORE::CString( mesh->getName().c_str() ) + " has no material";
            return false;
        }
        const Ogre::SubMesh* subMesh = mesh->getSubMesh( s );
        if ( !subMesh->useSharedVertices && GUCEF_NULL == subMesh->vertexData )
        {
            problem = "a submesh of the mesh " + CORE::CString( mesh->getName().c_str() ) + " has no vertices";
            return false;
        }
        if ( subMesh->useSharedVertices && GUCEF_NULL == mesh->sharedVertexData )
        {
            problem = "a submesh of the mesh " + CORE::CString( mesh->getName().c_str() ) + " has no vertices";
            return false;
        }
    }

    // the levels that can be drawn: up to the first that is a mesh of its own without materials here, or that a submesh lacks
    const UInt32 levelCount = mesh->getNumLodLevels() > 0 ? (UInt32) mesh->getNumLodLevels() : 1;
    GUCEF::vector< Ogre::MeshPtr > levelMeshes( 1, mesh );
    for ( UInt32 lod=1; lod<levelCount; ++lod )
    {
        const Ogre::MeshLodUsage& usage = mesh->getLodLevel( (unsigned short) lod );
        if ( usage.manualName.empty() )
        {
            bool isComplete = true;
            for ( size_t s=0; s<mesh->getNumSubMeshes(); ++s )
                isComplete = isComplete && lod <= (UInt32) mesh->getSubMesh( s )->mLodFaceList.size() && GUCEF_NULL != mesh->getSubMesh( s )->mLodFaceList[ lod - 1 ];
            if ( !isComplete )
                break;
            levelMeshes.push_back( mesh );
            continue;
        }
        const Ogre::MeshPtr& own = usage.manualMesh;
        if ( lod >= materialsOfLevels.size() || !own || 0 == own->getNumSubMeshes() || materialsOfLevels[ lod ].size() < own->getNumSubMeshes() )
            break;
        bool isComplete = true;
        for ( size_t s=0; s<own->getNumSubMeshes(); ++s )
        {
            const Ogre::SubMesh* subMesh = own->getSubMesh( s );
            isComplete = isComplete && materialsOfLevels[ lod ][ s ] && GUCEF_NULL != ( subMesh->useSharedVertices ? own->sharedVertexData : subMesh->vertexData );
        }
        if ( !isComplete )
            break;
        levelMeshes.push_back( own );
    }

    // per level its own vertex data, so every level has its own instance buffer: the shared vertices once, every other submesh once
    m_instanceTexCoord = texCoord;
    m_lodCount = (UInt32) levelMeshes.size();
    for ( UInt32 lod=0; lod<m_lodCount; ++lod )
    {
        const bool isOwnMesh = levelMeshes[ lod ] != mesh;
        AddLevel( *levelMeshes[ lod ], isOwnMesh ? materialsOfLevels[ lod ] : materials, isOwnMesh ? 0 : lod, lod, m_parts );
        m_partsPerLod.push_back( (UInt32) levelMeshes[ lod ]->getNumSubMeshes() );
        m_lodValues.push_back( 0 == lod ? std::numeric_limits< Float32 >::max() : (Float32) mesh->getLodLevel( (unsigned short) lod ).value );
    }
    UInt32 slots = m_lodCount;
    if ( shadowLevel < m_lodCount )
    {
        const bool isOwnMesh = levelMeshes[ shadowLevel ] != mesh;
        AddLevel( *levelMeshes[ shadowLevel ], isOwnMesh ? materialsOfLevels[ shadowLevel ] : materials, isOwnMesh ? 0 : shadowLevel, slots, m_shadowParts );
        m_shadowLevel = shadowLevel;
        ++slots;
    }
    m_lodBuffers.resize( slots );
    m_lodCapacity.assign( slots, 0 );
    m_lodInstances.resize( slots );
    m_isLodWritten.assign( slots, false );
    if ( slots > m_lodCount )
        for ( UInt32 i=0; i<instanceCount; ++i )
            m_lodInstances[ m_lodCount ].push_back( i );

    // the matrices of the instances with the placement of the mesh in them
    m_localRows.resize( (size_t) instanceCount * MatrixFloats );
    for ( UInt32 i=0; i<instanceCount; ++i )
        CInstanceCellPartition::MultiplyRows( &instanceRows[ (size_t) i * MatrixFloats ], rowsOfMesh, &m_localRows[ (size_t) i * MatrixFloats ] );
    m_worldRows.resize( m_localRows.size() );

    m_mesh = mesh;
    m_instanceCount = instanceCount;
    for ( size_t v=0; v<m_vertexData.size(); ++v )
        if ( CSkinningLayout::HasLayout( *m_vertexData[ v ]->vertexDeclaration ) )
            m_isSkinned = true;
    m_visibleFrom = visibleFrom;
    m_visibleTo = visibleTo;
    m_meshRadius = mesh->getBoundingSphereRadius();
    m_bounds.setExtents( boundsMin[ 0 ], boundsMin[ 1 ], boundsMin[ 2 ], boundsMax[ 0 ], boundsMax[ 1 ], boundsMax[ 2 ] );
    const Ogre::Vector3 extent( std::max( fabsf( boundsMin[ 0 ] ), fabsf( boundsMax[ 0 ] ) ),
                                std::max( fabsf( boundsMin[ 1 ] ), fabsf( boundsMax[ 1 ] ) ),
                                std::max( fabsf( boundsMin[ 2 ] ), fabsf( boundsMax[ 2 ] ) ) );
    m_radius = extent.length();
    // Ogre measures the distance to the node, which is the centre of the cell, and adds the bounding radius
    setRenderingDistance( visibleTo );
    SetAllInLod( 0 );
    UpdatePartParameters();

    // a skinned mesh has the slot of the first palette matrix of the instance as its first attribute, -1 (no skinning) until it is set
    if ( m_isSkinned )
    {
        const TUInt32Vector none( m_instanceCount, NoPaletteBase );
        if ( !SetPaletteBases( none, problem ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CInstancedCellRenderable::GetPaletteBaseAttributeName( void )
{GUCEF_TRACE;

    static const CORE::CString name( "GucefSkinningPaletteBase" );
    return name;
}

/*-------------------------------------------------------------------------*/

bool
CInstancedCellRenderable::IsSkinned( void ) const
{GUCEF_TRACE;

    return m_isSkinned;
}

/*-------------------------------------------------------------------------*/

bool
CInstancedCellRenderable::SetPaletteBases( const TUInt32Vector& bases, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_isSkinned )
    {
        problem = "the mesh has no skinning vertex layout (CSkinningLayout)";
        return false;
    }
    if ( bases.size() != (size_t) m_instanceCount )
    {
        problem = "there are " + CORE::UInt32ToString( (UInt32) bases.size() ) + " palette bases where the " + CORE::UInt32ToString( m_instanceCount ) + " instances need one each";
        return false;
    }
    TFloatVector values( bases.size() * 4, 0.0f );
    for ( size_t i=0; i<bases.size(); ++i )
        values[ i * 4 ] = NoPaletteBase == bases[ i ] ? -1.0f : (Float32) bases[ i ];
    UInt32 texCoord = 0;
    if ( !SetInstanceAttribute( GetPaletteBaseAttributeName(), values, texCoord, problem ) )
        return false;
    // the shader reads the base from the first attribute
    if ( texCoord != m_instanceTexCoord + 3 )
    {
        problem = "the attribute of the palette base is not the first attribute of the instances";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CInstancedCellRenderable::GetInstanceCount( void ) const
{GUCEF_TRACE;

    return m_instanceCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CInstancedCellRenderable::GetInstanceTexCoord( void ) const
{GUCEF_TRACE;

    return m_instanceTexCoord;
}

/*-------------------------------------------------------------------------*/

UInt32
CInstancedCellRenderable::GetInstanceFloatCount( void ) const
{GUCEF_TRACE;

    return MatrixFloats + 4 * (UInt32) m_attributeNames.size();
}

/*-------------------------------------------------------------------------*/

bool
CInstancedCellRenderable::SetInstanceAttribute( const CORE::CString& name, const TFloatVector& values, UInt32& texCoord, CORE::CString& problem )
{GUCEF_TRACE;

    if ( m_parts.empty() )
    {
        problem = "the object is not set up";
        return false;
    }
    if ( values.size() != (size_t) m_instanceCount * 4 )
    {
        problem = "the attribute " + name + " has " + CORE::UInt32ToString( (UInt32) values.size() ) + " values where the "
                + CORE::UInt32ToString( m_instanceCount ) + " instances need 4 each";
        return false;
    }
    for ( size_t i=0; i<m_attributeNames.size(); ++i )
    {
        if ( m_attributeNames[ i ] == name )
        {
            m_attributeValues[ i ] = values;
            m_isLodWritten.assign( m_lodInstances.size(), false );
            texCoord = m_instanceTexCoord + 3 + (UInt32) i;
            return true;
        }
    }
    const UInt32 next = m_instanceTexCoord + 3 + (UInt32) m_attributeNames.size();
    if ( next > MaxTexCoord )
    {
        problem = "there is no texture coordinate left for the attribute " + name + " of the instances of the mesh " + CORE::CString( m_mesh->getName().c_str() );
        return false;
    }
    m_attributeNames.push_back( name );
    m_attributeValues.push_back( values );
    UpdateLayout();
    texCoord = next;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInstancedCellRenderable::RemoveInstanceAttribute( const CORE::CString& name )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_attributeNames.size(); ++i )
    {
        if ( m_attributeNames[ i ] == name )
        {
            m_attributeNames.erase( m_attributeNames.begin() + i );
            m_attributeValues.erase( m_attributeValues.begin() + i );
            UpdateLayout();
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CInstancedCellRenderable::GetInstanceAttributeTexCoord( const CORE::CString& name, UInt32& texCoord ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_attributeNames.size(); ++i )
    {
        if ( m_attributeNames[ i ] == name )
        {
            texCoord = m_instanceTexCoord + 3 + (UInt32) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CInstancedCellRenderable::GetInstanceAttributeCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_attributeNames.size();
}

/*-------------------------------------------------------------------------*/

void
CInstancedCellRenderable::UpdateLayout( void )
{GUCEF_TRACE;

    // the instance vertex grows or shrinks: every buffer is made again at the next draw
    for ( size_t v=0; v<m_vertexData.size(); ++v )
        DeclareInstanceElements( *m_vertexData[ v ], (unsigned short) m_instanceSource[ v ], m_instanceTexCoord, (UInt32) m_attributeNames.size() );
    for ( size_t lod=0; lod<m_lodBuffers.size(); ++lod )
    {
        m_lodBuffers[ lod ].reset();
        m_lodCapacity[ lod ] = 0;
        m_isLodWritten[ lod ] = false;
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CInstancedCellRenderable::GetLodCount( void ) const
{GUCEF_TRACE;

    return m_lodCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CInstancedCellRenderable::GetCurrentLod( void ) const
{GUCEF_TRACE;

    return m_lod;
}

/*-------------------------------------------------------------------------*/

bool
CInstancedCellRenderable::IsLodPerInstance( void ) const
{GUCEF_TRACE;

    return m_isLodPerInstance;
}

/*-------------------------------------------------------------------------*/

void
CInstancedCellRenderable::GetLodInstanceCounts( TUInt32Vector& counts ) const
{GUCEF_TRACE;

    counts.clear();
    for ( size_t lod=0; lod<m_lodCount; ++lod )
        counts.push_back( (UInt32) m_lodInstances[ lod ].size() );
}

/*-------------------------------------------------------------------------*/

UInt32
CInstancedCellRenderable::GetBinCount( void ) const
{GUCEF_TRACE;

    return m_binCount;
}

/*-------------------------------------------------------------------------*/

void
CInstancedCellRenderable::SetLodDitherBand( Float32 band )
{GUCEF_TRACE;

    m_lodDitherBand = band > 0.0f ? band : 0.0f;
    m_isBinned = false;
    UpdatePartParameters();
}

/*-------------------------------------------------------------------------*/

Float32
CInstancedCellRenderable::GetLodDitherBand( void ) const
{GUCEF_TRACE;

    return m_lodDitherBand;
}

/*-------------------------------------------------------------------------*/

UInt32
CInstancedCellRenderable::GetRenderableCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_parts.size();
}

/*-------------------------------------------------------------------------*/

Ogre::Renderable*
CInstancedCellRenderable::GetRenderable( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_parts.size() ? m_parts[ index ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CInstancedCellRenderable::GetRenderableSource( UInt32 index, UInt32& subMesh, UInt32& lod ) const
{GUCEF_TRACE;

    if ( index >= m_parts.size() )
        return false;
    subMesh = m_parts[ index ]->GetSubMesh();
    lod = m_parts[ index ]->GetLod();
    return true;
}

/*-------------------------------------------------------------------------*/

Ogre::MaterialPtr
CInstancedCellRenderable::GetRenderableMaterial( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_parts.size() ? m_parts[ index ]->getMaterial() : Ogre::MaterialPtr();
}

/*-------------------------------------------------------------------------*/

bool
CInstancedCellRenderable::SetRenderableMaterial( UInt32 index, const Ogre::MaterialPtr& material )
{GUCEF_TRACE;

    if ( index >= m_parts.size() || !material )
        return false;
    material->load();
    m_parts[ index ]->SetMaterial( material );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInstancedCellRenderable::IsInVisibleRange( void ) const
{GUCEF_TRACE;

    return m_inRange;
}

/*-------------------------------------------------------------------------*/

UInt32
CInstancedCellRenderable::GetBufferWriteCount( void ) const
{GUCEF_TRACE;

    return m_bufferWriteCount;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CInstancedCellRenderable::getMovableType( void ) const
{GUCEF_TRACE;

    return GetTypeName();
}

/*-------------------------------------------------------------------------*/

const Ogre::AxisAlignedBox&
CInstancedCellRenderable::getBoundingBox( void ) const
{GUCEF_TRACE;

    return m_bounds;
}

/*-------------------------------------------------------------------------*/

Ogre::Real
CInstancedCellRenderable::getBoundingRadius( void ) const
{GUCEF_TRACE;

    return m_radius;
}

/*-------------------------------------------------------------------------*/

bool
CInstancedCellRenderable::UpdateWorldRows( void )
{GUCEF_TRACE;

    const Ogre::Affine3& full = _getParentNodeFullTransform();
    Float32 world[ 12 ];
    for ( UInt32 r=0; r<3; ++r )
        for ( UInt32 c=0; c<4; ++c )
            world[ r * 4 + c ] = full[ r ][ c ];
    if ( m_isWorldKnown && 0 == memcmp( world, m_lastWorld, sizeof( world ) ) )
        return false;

    for ( UInt32 i=0; i<m_instanceCount; ++i )
        CInstanceCellPartition::MultiplyRows( world, &m_localRows[ (size_t) i * MatrixFloats ], &m_worldRows[ (size_t) i * MatrixFloats ] );
    memcpy( m_lastWorld, world, sizeof( world ) );
    m_isWorldKnown = true;
    m_isLodWritten.assign( m_lodInstances.size(), false );
    m_isBinned = false;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CInstancedCellRenderable::SetAllInLod( UInt32 lod )
{GUCEF_TRACE;

    m_lod = lod;
    for ( UInt32 l=0; l<m_lodCount; ++l )
    {
        if ( l != lod )
        {
            m_lodInstances[ l ].clear();
            continue;
        }
        if ( m_lodInstances[ l ].size() == m_instanceCount )
            continue;
        m_lodInstances[ l ].resize( m_instanceCount );
        for ( UInt32 i=0; i<m_instanceCount; ++i )
            m_lodInstances[ l ][ i ] = i;
        m_isLodWritten[ l ] = false;
    }
    m_isBinned = false;
}

/*-------------------------------------------------------------------------*/

void
CInstancedCellRenderable::SetLodLists( const TUInt32VectorVector& lists )
{GUCEF_TRACE;

    m_lod = m_lodCount;
    for ( UInt32 l=0; l<m_lodCount; ++l )
    {
        const TUInt32Vector& list = l < lists.size() ? lists[ l ] : TUInt32Vector();
        if ( list != m_lodInstances[ l ] )
        {
            m_lodInstances[ l ] = list;
            m_isLodWritten[ l ] = false;
        }
        if ( !list.empty() && m_lod == m_lodCount )
            m_lod = l;
    }
    if ( m_lod == m_lodCount )
        m_lod = 0;
}

/*-------------------------------------------------------------------------*/

bool
CInstancedCellRenderable::GetPerInstanceFactor( const Ogre::Camera& camera, Float32& factor, Float32& p00, Float32& p11 ) const
{GUCEF_TRACE;

    if ( m_mesh->getLodStrategy() != Ogre::ScreenRatioPixelCountLodStrategy::getSingletonPtr() || Ogre::PT_PERSPECTIVE != camera.getProjectionType() )
        return false;
    const Ogre::Matrix4& projection = camera.getProjectionMatrix();
    p00 = (Float32) projection[ 0 ][ 0 ];
    p11 = (Float32) projection[ 1 ][ 1 ];
    // the screen ratio of the mesh sphere at distance 1: the value of an instance is this times its scale squared over its distance squared
    factor = CInstanceCellPartition::ComputeScreenRatio( m_meshRadius, 1.0f, p00, p11 );
    return factor > 0.0f;
}

/*-------------------------------------------------------------------------*/

void
CInstancedCellRenderable::ChooseLods( const Ogre::Camera& camera )
{GUCEF_TRACE;

    const Ogre::Camera* lodCamera = camera.getLodCamera();
    Float32 factor = 0.0f, p00 = 0.0f, p11 = 0.0f;
    const bool wasPerInstance = m_isLodPerInstance;
    const Float32 previousFactor = m_lodFactor;
    if ( m_lodCount <= 1 || !GetPerInstanceFactor( *lodCamera, factor, p00, p11 ) )
    {
        // one level for the cell: that of the mesh strategy at the centre of the cell
        m_isLodPerInstance = false;
        m_lodFactor = 0.0f;
        UInt32 lod = 0;
        if ( m_lodCount > 1 )
        {
            const Ogre::Real value = m_mesh->getLodStrategy()->getValue( this, &camera );
            lod = CInstanceCellPartition::ClampLodIndex( m_mesh->getLodIndex( value ), m_lodCount );
        }
        SetAllInLod( lod );
        if ( wasPerInstance )
            UpdatePartParameters();
        return;
    }
    m_isLodPerInstance = true;
    m_lodFactor = factor;

    // the values the instances of the cell can have: the largest at the nearest point of the cell with the largest scale
    const Ogre::Vector3 cameraPos = lodCamera->getDerivedPosition();
    Float32 nearest = 0.0f, farthest = 0.0f;
    GetBoxDistances( getWorldBoundingBox( true ), cameraPos, nearest, farthest );
    Float32 smallestScale = std::numeric_limits< Float32 >::max(), largestScale = 0.0f;
    for ( UInt32 i=0; i<m_instanceCount; ++i )
    {
        const Float32 scale = CInstanceCellPartition::GetLargestScale( &m_worldRows[ (size_t) i * MatrixFloats ] );
        smallestScale = std::min( smallestScale, scale );
        largestScale = std::max( largestScale, scale );
    }
    const Float32 highest = nearest > 0.0f ? CInstanceCellPartition::ComputeScreenRatio( m_meshRadius * largestScale, nearest * nearest, p00, p11 )
                                           : std::numeric_limits< Float32 >::max();
    const Float32 lowest = CInstanceCellPartition::ComputeScreenRatio( m_meshRadius * smallestScale, farthest * farthest, p00, p11 );
    const UInt32 finest = CInstanceCellPartition::SelectLod( highest, m_lodValues );
    const UInt32 coarsest = CInstanceCellPartition::SelectLod( lowest, m_lodValues );
    const bool isClearOfBand = 0.0f == m_lodDitherBand || coarsest + 1 >= m_lodCount || lowest > m_lodValues[ coarsest + 1 ] * ( 1.0f + m_lodDitherBand );
    if ( finest == coarsest && isClearOfBand )
    {
        SetAllInLod( coarsest );
    }
    else
    {
        const Float32 tolerance = m_radius / 16.0f;
        const Float32 dx = cameraPos.x - m_binCamera[ 0 ], dy = cameraPos.y - m_binCamera[ 1 ], dz = cameraPos.z - m_binCamera[ 2 ];
        const bool hasMoved = dx * dx + dy * dy + dz * dz > tolerance * tolerance;
        const bool hasNewProjection = fabsf( factor - m_binFactor ) > 1e-5f * m_binFactor;
        if ( !m_isBinned || hasMoved || hasNewProjection )
        {
            const Float32 position[ 3 ] = { cameraPos.x, cameraPos.y, cameraPos.z };
            CInstanceCellPartition::TIndexVectorVector bins;
            CInstanceCellPartition::TFloatVector fades;
            CInstanceCellPartition::BinByLod( &m_worldRows[ 0 ], m_instanceCount, position, m_meshRadius, p00, p11, m_lodValues,
                                              m_lodDitherBand, bins, fades, tolerance );
            SetLodLists( bins );
            for ( UInt32 a=0; a<3; ++a )
                m_binCamera[ a ] = position[ a ];
            m_binFactor = factor;
            m_isBinned = true;
            ++m_binCount;
        }
    }
    if ( !wasPerInstance || previousFactor != factor )
        UpdatePartParameters();
}

/*-------------------------------------------------------------------------*/

void
CInstancedCellRenderable::UpdatePartParameters( void )
{GUCEF_TRACE;

    const Ogre::Vector4 range( m_visibleFrom, m_visibleTo, 0.0f, 0.0f );
    for ( size_t i=0; i<m_parts.size(); ++i )
    {
        const UInt32 lod = m_parts[ i ]->GetLod();
        Ogre::Vector4 region( 0.0f, 0.0f, 0.0f, 0.0f );
        if ( m_isLodPerInstance )
        {
            region.x = 0 == lod ? 0.0f : m_lodValues[ lod ];
            region.y = lod + 1 < m_lodCount ? m_lodValues[ lod + 1 ] : 0.0f;
            region.z = m_lodDitherBand;
            region.w = m_lodFactor;
        }
        m_parts[ i ]->setCustomParameter( CTransformSubRenderState::RangeParameterIndex, range );
        m_parts[ i ]->setCustomParameter( CTransformSubRenderState::LodParameterIndex, region );
    }
    for ( size_t i=0; i<m_shadowParts.size(); ++i )
    {
        m_shadowParts[ i ]->setCustomParameter( CTransformSubRenderState::RangeParameterIndex, range );
        m_shadowParts[ i ]->setCustomParameter( CTransformSubRenderState::LodParameterIndex, Ogre::Vector4( 0.0f, 0.0f, 0.0f, 0.0f ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CInstancedCellRenderable::SetSway( Float32 way, UInt32 impostorLevel )
{GUCEF_TRACE;

    m_sway = way > 0.0f ? way : 0.0f;
    m_impostorLevel = impostorLevel;
    if ( !m_mesh )
        return;
    const Ogre::AxisAlignedBox& box = m_mesh->getBounds();
    const Float32 foot = box.isFinite() ? (Float32) box.getMinimum().y : 0.0f;
    const Float32 height = box.isFinite() ? (Float32) box.getSize().y : 0.0f;
    for ( size_t i=0; i<m_parts.size(); ++i )
        m_parts[ i ]->setCustomParameter( CTransformSubRenderState::SwayShapeParameterIndex,
                                          Ogre::Vector4( foot, height, m_sway, m_parts[ i ]->GetLod() == impostorLevel ? 1.0f : 0.0f ) );
    for ( size_t i=0; i<m_shadowParts.size(); ++i )
        m_shadowParts[ i ]->setCustomParameter( CTransformSubRenderState::SwayShapeParameterIndex, Ogre::Vector4( foot, height, m_sway, 0.0f ) );
    UpdateWind();
}

/*-------------------------------------------------------------------------*/

Float32
CInstancedCellRenderable::GetSway( void ) const
{GUCEF_TRACE;

    return m_sway;
}

/*-------------------------------------------------------------------------*/

void
CInstancedCellRenderable::UpdateWind( void )
{GUCEF_TRACE;

    if ( !( m_sway > 0.0f ) )
        return;
    const CWindSettings& settings = COgreGlobal::Instance()->GetWindSettings();
    const Ogre::Real elapsed = Ogre::ControllerManager::getSingleton().getElapsedTime();
    const MATH::TFloat32Vector3D& direction = settings.GetDirection();
    const Ogre::Vector4 wind( direction.x, direction.z, settings.GetStrength(), elapsed * settings.GetSpeed() );
    for ( size_t i=0; i<m_parts.size(); ++i )
        m_parts[ i ]->setCustomParameter( CTransformSubRenderState::SwayWindParameterIndex, wind );
    for ( size_t i=0; i<m_shadowParts.size(); ++i )
        m_shadowParts[ i ]->setCustomParameter( CTransformSubRenderState::SwayWindParameterIndex, wind );
}

/*-------------------------------------------------------------------------*/

UInt32
CInstancedCellRenderable::GetShadowLevel( void ) const
{GUCEF_TRACE;

    return m_shadowLevel;
}

/*-------------------------------------------------------------------------*/

bool
CInstancedCellRenderable::IsDrawingShadows( void ) const
{GUCEF_TRACE;

    return !m_shadowParts.empty() && GUCEF_NULL != mManager && Ogre::SceneManager::IRS_RENDER_TO_TEXTURE == mManager->_getCurrentRenderStage();
}

/*-------------------------------------------------------------------------*/

void
CInstancedCellRenderable::_notifyCurrentCamera( Ogre::Camera* camera )
{GUCEF_TRACE;

    Ogre::MovableObject::_notifyCurrentCamera( camera );
    if ( GUCEF_NULL == mParentNode || m_parts.empty() )
        return;

    const Ogre::Real distance = sqrtf( mParentNode->getSquaredViewDepth( camera->getLodCamera() ) );
    m_inRange = CInstanceCellPartition::IsInVisibleRange( distance, getBoundingRadiusScaled(), m_visibleFrom, m_visibleTo );
    if ( !m_inRange )
        return;
    UpdateWorldRows();
    UpdateWind();
    // the shadow level is the same for every instance and camera
    if ( !IsDrawingShadows() )
        ChooseLods( *camera );
}

/*-------------------------------------------------------------------------*/

bool
CInstancedCellRenderable::isVisible( void ) const
{GUCEF_TRACE;

    return m_inRange && Ogre::MovableObject::isVisible();
}

/*-------------------------------------------------------------------------*/

void
CInstancedCellRenderable::WriteInstanceBuffers( void )
{GUCEF_TRACE;

    UpdateWorldRows();
    const UInt32 floats = GetInstanceFloatCount();
    const bool isForShadows = IsDrawingShadows();
    for ( UInt32 lod=0; lod<(UInt32) m_lodInstances.size(); ++lod )
    {
        // the buffer of the shadow level is written when shadows are drawn, those of the camera when it draws
        if ( ( lod >= m_lodCount ) != isForShadows )
            continue;
        const TUInt32Vector& instances = m_lodInstances[ lod ];
        if ( m_isLodWritten[ lod ] || instances.empty() )
            continue;

        if ( m_lodCapacity[ lod ] < instances.size() )
        {
            // grows to twice what it was, so a level whose list changes often is not made again every time
            const UInt32 capacity = std::min( m_instanceCount, std::max( (UInt32) instances.size(), 2 * m_lodCapacity[ lod ] ) );
            m_lodBuffers[ lod ] = Ogre::HardwareBufferManager::getSingleton().createVertexBuffer( floats * sizeof( Float32 ), capacity, Ogre::HBU_CPU_TO_GPU );
            m_lodBuffers[ lod ]->setIsInstanceData( true );
            m_lodBuffers[ lod ]->setInstanceDataStepRate( 1 );
            m_lodCapacity[ lod ] = capacity;
            for ( size_t v=0; v<m_vertexData.size(); ++v )
            {
                if ( m_vertexDataLod[ v ] == lod )
                    m_vertexData[ v ]->vertexBufferBinding->setBinding( (unsigned short) m_instanceSource[ v ], m_lodBuffers[ lod ] );
            }
        }

        Ogre::HardwareBufferLockGuard lock( m_lodBuffers[ lod ].get(), Ogre::HardwareBuffer::HBL_DISCARD );
        Float32* dest = static_cast< Float32* >( lock.pData );
        for ( size_t n=0; n<instances.size(); ++n, dest += floats )
        {
            const UInt32 i = instances[ n ];
            memcpy( dest, &m_worldRows[ (size_t) i * MatrixFloats ], MatrixFloats * sizeof( Float32 ) );
            for ( size_t a=0; a<m_attributeValues.size(); ++a )
                memcpy( dest + MatrixFloats + a * 4, &m_attributeValues[ a ][ (size_t) i * 4 ], 4 * sizeof( Float32 ) );
        }
        m_isLodWritten[ lod ] = true;
        ++m_bufferWriteCount;
    }
}

/*-------------------------------------------------------------------------*/

void
CInstancedCellRenderable::_updateRenderQueue( Ogre::RenderQueue* queue )
{GUCEF_TRACE;

    if ( m_parts.empty() || GUCEF_NULL == mParentNode || !isVisible() )
        return;

    WriteInstanceBuffers();
    if ( IsDrawingShadows() )
    {
        for ( size_t i=0; i<m_shadowParts.size(); ++i )
        {
            m_shadowParts[ i ]->SetInstanceCount( m_instanceCount );
            if ( mRenderQueueIDSet )
                queue->addRenderable( m_shadowParts[ i ], mRenderQueueID, mRenderQueuePriority );
            else
                queue->addRenderable( m_shadowParts[ i ] );
        }
        return;
    }
    size_t first = 0;
    for ( UInt32 lod=0; lod<m_lodCount && lod<m_partsPerLod.size(); ++lod )
    {
        const UInt32 count = (UInt32) m_lodInstances[ lod ].size();
        const size_t end = first + m_partsPerLod[ lod ];
        for ( size_t i=first; i<end && i<m_parts.size(); ++i )
        {
            m_parts[ i ]->SetInstanceCount( count );
            if ( 0 == count )
                continue;
            if ( mRenderQueueIDSet )
                queue->addRenderable( m_parts[ i ], mRenderQueueID, mRenderQueuePriority );
            else
                queue->addRenderable( m_parts[ i ] );
        }
        first = end;
    }
}

/*-------------------------------------------------------------------------*/

void
CInstancedCellRenderable::visitRenderables( Ogre::Renderable::Visitor* visitor, bool debugRenderables )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_parts.size(); ++i )
        visitor->visit( m_parts[ i ], static_cast< Ogre::ushort >( m_parts[ i ]->GetLod() ), false );
    for ( size_t i=0; i<m_shadowParts.size(); ++i )
        visitor->visit( m_shadowParts[ i ], static_cast< Ogre::ushort >( m_shadowLevel ), false );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
