/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#include <algorithm>
#include <string.h>

#include "Animation/OgreSkeletonInstance.h"
#include "IrradianceField/OgreIrradianceField.h"
#include "OgreBitwise.h"
#include "OgreHlmsCompute.h"
#include "OgreHlmsManager.h"
#include "OgreHlmsPbs.h"
#include "OgreHlmsPbsDatablock.h"
#include "OgreItem.h"
#include "OgreLight.h"
#include "OgreMesh2.h"
#include "OgreMeshManager2.h"
#include "OgreRenderSystem.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreSubMesh2.h"
#include "Vao/OgreIndexBufferPacked.h"
#include "Vao/OgreVaoManager.h"
#include "Vao/OgreVertexArrayObject.h"
#include "Vao/OgreVertexBufferDownloadHelper.h"
#include "Vct/OgreVctLighting.h"
#include "Vct/OgreVctVoxelizer.h"

#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#include "pluginglueOGRENEXT_COgreNextIndirectLight.h"

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
#include "osx/pluginglueOGRENEXT_MetalDevice.h"
#endif
#include "pluginglueOGRENEXT_COgreNextInstanceCell.h"
#include "pluginglueOGRENEXT_COgreNextMaterialExtension.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 EndOfVoxelQueues = 200;
const UInt32 ProbesPerFrame = 512;

// a scene that is being loaded gets its voxels again at most this often
const Float32 SecondsBetweenChecks = 1.0f;

/*-------------------------------------------------------------------------*/

Float32
GetBrightest( const Ogre::ColourValue& colour )
{GUCEF_TRACE;

    const Float32 redGreen = colour.r > colour.g ? colour.r : colour.g;
    return redGreen > colour.b ? redGreen : colour.b;
}

/*-------------------------------------------------------------------------*/

/** What FindMissing() tells for a render system whose textures cannot be read and written in all formats */
static const char* const ReadWriteTexturesMissing = "read and write access to textures of all formats";

/*-------------------------------------------------------------------------*/

/** What the voxels and the probes need and the render system does not have, empty for nothing */
CORE::CString
FindMissing( void )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == root || GUCEF_NULL == root->getRenderSystem() || GUCEF_NULL == root->getRenderSystem()->getCapabilities() || GUCEF_NULL == root->getHlmsManager()->getComputeHlms() )
        return "initialised render system";
    if ( !root->getRenderSystem()->getCapabilities()->hasCapability( Ogre::RSC_COMPUTE_PROGRAM ) )
        return "compute shaders";

    // The voxelizer reads and writes the voxel textures of a few formats, which a Metal device of
    // the first read-write tier can do for textures of one channel of 32 bits only
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
    if ( root->getRenderSystem()->getName().find( "Metal" ) != Ogre::String::npos &&
         !MetalHasReadWriteTexturesOfAllFormats( root->getRenderSystem()->getCapabilities()->getDeviceName().c_str() ) )
        return ReadWriteTexturesMissing;
    #endif

    const char* const jobs[] = { "VCT/Voxelizer", "VCT/LightInjection", "IrradianceField/Gen" };
    for ( size_t j=0; j<sizeof( jobs ) / sizeof( jobs[ 0 ] ); ++j )
    {
        if ( GUCEF_NULL == root->getHlmsManager()->getComputeHlms()->findComputeJobNoThrow( jobs[ j ] ) )
            return CORE::CString( "compute job " ) + jobs[ j ];
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

/** Whether the voxels can have an Item: all of it an opaque surface of the PBS */
bool
IsForVoxels( const COgreNextHlmsPbs& hlms, const Ogre::Item& item )
{GUCEF_TRACE;

    if ( !item.isVisible() || !item.isAttached() || item.getRenderQueueGroup() >= EndOfVoxelQueues || 0 == item.getNumSubItems() )
        return false;
    for ( size_t s=0; s<item.getNumSubItems(); ++s )
    {
        const Ogre::HlmsDatablock* datablock = item.getSubItem( s )->getDatablock();
        if ( GUCEF_NULL == datablock || datablock->getCreator() != &hlms || datablock->getBlendblock( false )->isAutoTransparent() )
            return false;
        const COgreNextMaterialExtension* extension = hlms.GetMaterialExtension( *datablock );
        Ogre::Vector3 centre, halfSize;
        Ogre::ColourValue colour;
        if ( GUCEF_NULL != extension && 0 != extension->GetProperty( "gucef_impostor" ) && !extension->GetBody( centre, halfSize, colour ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The four values of a vertex element for the bones: indices, or weights from 0 to 1 */
void
ReadBoneValues( const Ogre::uint8* data, Ogre::VertexElementType type, Float32 values[ 4 ] )
{GUCEF_TRACE;

    values[ 0 ] = values[ 1 ] = values[ 2 ] = values[ 3 ] = 0.0f;
    const size_t count = Ogre::v1::VertexElement::getTypeCount( type );
    for ( size_t i=0; i<count && i<4; ++i )
    {
        Ogre::uint16 word = 0;
        switch ( type )
        {
            case Ogre::VET_UBYTE4:
                values[ i ] = (Float32) data[ i ];
                break;
            case Ogre::VET_UBYTE4_NORM:
                values[ i ] = (Float32) data[ i ] / 255.0f;
                break;
            case Ogre::VET_USHORT2:
            case Ogre::VET_USHORT4:
                memcpy( &word, data + i * 2, 2 );
                values[ i ] = (Float32) word;
                break;
            case Ogre::VET_USHORT2_NORM:
            case Ogre::VET_USHORT4_NORM:
                memcpy( &word, data + i * 2, 2 );
                values[ i ] = (Float32) word / 65535.0f;
                break;
            case Ogre::VET_HALF2:
            case Ogre::VET_HALF4:
                memcpy( &word, data + i * 2, 2 );
                values[ i ] = Ogre::Bitwise::halfToFloat( word );
                break;
            case Ogre::VET_FLOAT1:
            case Ogre::VET_FLOAT2:
            case Ogre::VET_FLOAT3:
            case Ogre::VET_FLOAT4:
                memcpy( &values[ i ], data + i * 4, 4 );
                break;
            default:
                break;
        }
    }
}

/*-------------------------------------------------------------------------*/

/** Items without a node that have the surface of Items with a skeleton, in the world and in the pose of the moment. They are gone with the object */
class CPosedItems
{
    public:

    explicit CPosedItems( Ogre::SceneManager& sceneManager )
        : m_sceneManager( &sceneManager )
        , m_items()
        , m_meshes()
    {GUCEF_TRACE;}

    ~CPosedItems()
    {GUCEF_TRACE;

        for ( size_t i=0; i<m_items.size(); ++i )
            m_sceneManager->destroyItem( m_items[ i ] );
        Ogre::VaoManager* vaoManager = m_sceneManager->getDestinationRenderSystem()->getVaoManager();
        for ( size_t m=0; m<m_meshes.size(); ++m )
        {
            // the indices are those of the mesh that has the skeleton
            for ( unsigned s=0; s<m_meshes[ m ]->getNumSubMeshes(); ++s )
            {
                Ogre::VertexArrayObjectArray* vaos = m_meshes[ m ]->getSubMesh( s )->mVao;
                for ( size_t v=0; v<vaos[ Ogre::VpNormal ].size(); ++v )
                {
                    Ogre::VertexBufferPacked* vertices = vaos[ Ogre::VpNormal ][ v ]->getBaseVertexBuffer();
                    vaoManager->destroyVertexArrayObject( vaos[ Ogre::VpNormal ][ v ] );
                    vaoManager->destroyVertexBuffer( vertices );
                }
                vaos[ Ogre::VpNormal ].clear();
                vaos[ Ogre::VpShadow ].clear();
            }
            Ogre::MeshManager::getSingleton().remove( m_meshes[ m ] );
        }
    }

    /** The bones have to be up to date. NULL when the mesh has a part without indices or bones */
    Ogre::Item* Add( Ogre::Item& item )
    {GUCEF_TRACE;

        static UInt32 counter = 0;
        Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().createManual( ( "GucefIndirectLightPose" + CORE::ToString( ++counter ) ).STL_String(), Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME );
        m_meshes.push_back( mesh );
        Ogre::Aabb box( Ogre::Aabb::BOX_NULL );
        for ( unsigned s=0; s<item.getMesh()->getNumSubMeshes(); ++s )
        {
            if ( !AddPart( *item.getMesh()->getSubMesh( s ), *item.getSkeletonInstance(), *mesh, box ) )
                return GUCEF_NULL;
        }
        mesh->_setBounds( box, false );
        mesh->_setBoundingSphereRadius( box.getRadius() );
        Ogre::Item* posed = m_sceneManager->createItem( mesh );
        m_items.push_back( posed );
        for ( size_t s=0; s<item.getNumSubItems(); ++s )
            posed->getSubItem( s )->setDatablock( item.getSubItem( s )->getDatablock() );
        return posed;
    }

    private:

    static bool AddPart( const Ogre::SubMesh& source, const Ogre::SkeletonInstance& skeleton, Ogre::Mesh& mesh, Ogre::Aabb& box )
    {GUCEF_TRACE;

        Ogre::VertexArrayObject* vao = source.mVao[ Ogre::VpNormal ].empty() ? GUCEF_NULL : source.mVao[ Ogre::VpNormal ].front();
        if ( GUCEF_NULL == vao || GUCEF_NULL == vao->getIndexBuffer() || source.mBlendIndexToBoneIndexMap.empty() )
            return false;
        Ogre::VertexElementSemanticFullArray semantics;
        semantics.push_back( Ogre::VES_POSITION );
        semantics.push_back( Ogre::VES_NORMAL );
        semantics.push_back( Ogre::VES_TEXTURE_COORDINATES );
        semantics.push_back( Ogre::VES_BLEND_INDICES );
        semantics.push_back( Ogre::VES_BLEND_WEIGHTS );
        Ogre::VertexBufferDownloadHelper helper;
        helper.queueDownload( vao, semantics );
        const Ogre::VertexBufferDownloadHelper::DownloadData* const elements = helper.getDownloadData().data();
        const Ogre::uint8* data[ 5 ];
        helper.map( data );
        const size_t count = vao->getBaseVertexBuffer()->getNumElements();
        const size_t boneCount = source.mBlendIndexToBoneIndexMap.size();
        GUCEF::vector< Ogre::Matrix4 > bones( boneCount );
        for ( size_t b=0; b<boneCount; ++b )
        {
            OGRE_ALIGNED_DECL( Ogre::Matrix4, bone, OGRE_SIMD_ALIGNMENT );
            skeleton._getBoneFullTransform( source.mBlendIndexToBoneIndexMap[ b ] ).store( &bone );
            bones[ b ] = bone;
        }
        const bool hasBones = GUCEF_NULL != data[ 3 ] && GUCEF_NULL != data[ 0 ];
        float* vertices = hasBones ? reinterpret_cast< float* >( OGRE_MALLOC_SIMD( count * 8 * sizeof( float ), Ogre::MEMCATEGORY_GEOMETRY ) ) : GUCEF_NULL;
        for ( size_t v=0; hasBones && v<count; ++v )
        {
            const Ogre::Vector3 place = Ogre::VertexBufferDownloadHelper::getVector4( data[ 0 ] + v * elements[ 0 ].srcBytesPerVertex + elements[ 0 ].srcOffset, *elements[ 0 ].origElements ).xyz();
            Ogre::Vector3 normal( Ogre::Vector3::UNIT_Y );
            if ( GUCEF_NULL != data[ 1 ] )
                normal = Ogre::VertexBufferDownloadHelper::getNormal( data[ 1 ] + v * elements[ 1 ].srcBytesPerVertex + elements[ 1 ].srcOffset, *elements[ 1 ].origElements );
            Ogre::Vector4 uv( 0.0f, 0.0f, 0.0f, 0.0f );
            if ( GUCEF_NULL != data[ 2 ] )
                uv = Ogre::VertexBufferDownloadHelper::getVector4( data[ 2 ] + v * elements[ 2 ].srcBytesPerVertex + elements[ 2 ].srcOffset, *elements[ 2 ].origElements );
            Float32 indices[ 4 ], weights[ 4 ] = { 1.0f, 0.0f, 0.0f, 0.0f };
            ReadBoneValues( data[ 3 ] + v * elements[ 3 ].srcBytesPerVertex + elements[ 3 ].srcOffset, elements[ 3 ].origElements->mType, indices );
            if ( GUCEF_NULL != data[ 4 ] )
                ReadBoneValues( data[ 4 ] + v * elements[ 4 ].srcBytesPerVertex + elements[ 4 ].srcOffset, elements[ 4 ].origElements->mType, weights );
            Ogre::Vector3 posedPlace( Ogre::Vector3::ZERO ), posedNormal( Ogre::Vector3::ZERO );
            for ( UInt32 w=0; w<4; ++w )
            {
                const size_t bone = (size_t) indices[ w ];
                if ( weights[ w ] <= 0.0f || bone >= boneCount )
                    continue;
                const Ogre::Matrix4& matrix = bones[ bone ];
                posedPlace += matrix.transformAffine( place ) * weights[ w ];
                posedNormal += ( matrix.transformAffine( normal ) - matrix.getTrans() ) * weights[ w ];
            }
            posedNormal.normalise();
            float* const vertex = vertices + v * 8;
            for ( UInt32 a=0; a<3; ++a )
            {
                vertex[ a ] = (float) posedPlace[ a ];
                vertex[ 3 + a ] = (float) posedNormal[ a ];
            }
            vertex[ 6 ] = (float) uv.x;
            vertex[ 7 ] = (float) uv.y;
            box.merge( posedPlace );
        }
        helper.unmap();
        if ( !hasBones )
            return false;

        Ogre::VertexElement2Vec declaration;
        declaration.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT3, Ogre::VES_POSITION ) );
        declaration.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT3, Ogre::VES_NORMAL ) );
        declaration.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES ) );
        Ogre::VaoManager* vaoManager = Ogre::Root::getSingleton().getRenderSystem()->getVaoManager();
        Ogre::VertexBufferPackedVec buffers;
        try
        {
            buffers.push_back( vaoManager->createVertexBuffer( declaration, count, Ogre::BT_DEFAULT, vertices, false ) );
        }
        catch ( ... )
        {
            OGRE_FREE_SIMD( vertices, Ogre::MEMCATEGORY_GEOMETRY );
            throw;
        }
        OGRE_FREE_SIMD( vertices, Ogre::MEMCATEGORY_GEOMETRY );
        Ogre::VertexArrayObject* posed = vaoManager->createVertexArrayObject( buffers, vao->getIndexBuffer(), Ogre::OT_TRIANGLE_LIST );
        posed->setPrimitiveRange( vao->getPrimitiveStart(), vao->getPrimitiveCount() );
        Ogre::SubMesh* part = mesh.createSubMesh();
        part->mVao[ Ogre::VpNormal ].push_back( posed );
        part->mVao[ Ogre::VpShadow ].push_back( posed );
        return true;
    }

    CPosedItems( const CPosedItems& src );              /**< not implemented */
    CPosedItems& operator=( const CPosedItems& src );   /**< not implemented */

    private:

    Ogre::SceneManager* m_sceneManager;
    GUCEF::vector< Ogre::Item* > m_items;
    GUCEF::vector< Ogre::MeshPtr > m_meshes;
};

}

/*-------------------------------------------------------------------------*/

/** The boxes in the voxels that stand for impostors: one cube and a datablock for each colour */
class COgreNextIndirectLight::CBodies
{
    public:

    CBodies( COgreNextHlmsPbs& hlms, Ogre::SceneManager& sceneManager )
        : m_hlms( &hlms )
        , m_sceneManager( &sceneManager )
        , m_mesh()
        , m_items()
    {GUCEF_TRACE;}

    /** Nothing may use the items any more */
    ~CBodies()
    {GUCEF_TRACE;

        for ( TItemMap::iterator i=m_items.begin(); i!=m_items.end(); ++i )
        {
            const Ogre::IdString name = (*i).second->getSubItem( 0 )->getDatablock()->getName();
            m_sceneManager->destroyItem( (*i).second );
            m_hlms->destroyDatablock( name );
        }
        if ( m_mesh )
            Ogre::MeshManager::getSingleton().remove( m_mesh );
    }

    /**
     *  The item that stands for an item with an impostor and where it is, from the place of that item. NULL for another item. The box is
     *  thicker than a voxel along each axis: two sides in one voxel would have no direction together
     */
    Ogre::Item* Find( const Ogre::Item& item, const Ogre::Matrix4& place, Float32 voxel, Ogre::Matrix4& bodyPlace )
    {GUCEF_TRACE;

        const COgreNextMaterialExtension* extension = m_hlms->GetMaterialExtension( *item.getSubItem( 0 )->getDatablock() );
        Ogre::Vector3 centre, halfSize;
        Ogre::ColourValue colour;
        if ( GUCEF_NULL == extension || !extension->GetBody( centre, halfSize, colour ) )
            return GUCEF_NULL;
        for ( UInt32 a=0; a<3; ++a )
        {
            const Float32 scale = Ogre::Vector3( place[ 0 ][ a ], place[ 1 ][ a ], place[ 2 ][ a ] ).length();
            if ( scale > 0.0f )
                halfSize[ a ] = std::max( halfSize[ a ], 0.55f * voxel / scale );
        }
        Ogre::Matrix4 local;
        local.makeTransform( centre, halfSize, Ogre::Quaternion::IDENTITY );
        bodyPlace = place.concatenateAffine( local );
        const UInt32 key = colour.getAsRGBA();
        const TItemMap::const_iterator found = m_items.find( key );
        return m_items.end() != found ? (*found).second : MakeItem( key, colour );
    }

    private:

    typedef GUCEF::map< UInt32, Ogre::Item* > TItemMap;     /**< by colour */

    Ogre::Item* MakeItem( UInt32 key, const Ogre::ColourValue& colour )
    {GUCEF_TRACE;

        static UInt32 counter = 0;
        const Ogre::String name = ( "GucefIndirectLightBody" + CORE::ToString( ++counter ) ).STL_String();
        if ( !m_mesh )
            MakeMesh( name );
        Ogre::HlmsPbsDatablock* datablock = static_cast< Ogre::HlmsPbsDatablock* >( m_hlms->createDatablock( name, name, Ogre::HlmsMacroblock(), Ogre::HlmsBlendblock(), Ogre::HlmsParamVec(), false ) );
        datablock->setWorkflow( Ogre::HlmsPbsDatablock::MetallicWorkflow );
        datablock->setMetalness( 0.0f );
        datablock->setRoughness( 1.0f );
        datablock->setDiffuse( Ogre::Vector3( colour.r, colour.g, colour.b ) );
        Ogre::Item* item = m_sceneManager->createItem( m_mesh );
        item->setDatablock( datablock );
        m_items[ key ] = item;
        return item;
    }

    /** The cube from -1 to 1 */
    void MakeMesh( const Ogre::String& name )
    {GUCEF_TRACE;

        Ogre::VaoManager* vaoManager = m_sceneManager->getDestinationRenderSystem()->getVaoManager();
        Ogre::VertexElement2Vec elements;
        elements.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT3, Ogre::VES_POSITION ) );
        elements.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT3, Ogre::VES_NORMAL ) );
        elements.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES ) );
        const size_t vertexCount = 24, indexCount = 36;
        float* vertices = static_cast< float* >( OGRE_MALLOC_SIMD( vertexCount * 8 * sizeof( float ), Ogre::MEMCATEGORY_GEOMETRY ) );
        Ogre::uint16* indices = static_cast< Ogre::uint16* >( OGRE_MALLOC_SIMD( indexCount * sizeof( Ogre::uint16 ), Ogre::MEMCATEGORY_GEOMETRY ) );
        const float corners[ 4 ][ 2 ] = { { -1.0f, -1.0f }, { 1.0f, -1.0f }, { 1.0f, 1.0f }, { -1.0f, 1.0f } };
        float* vertex = vertices;
        Ogre::uint16* index = indices;
        for ( UInt32 face=0; face<6; ++face )
        {
            const UInt32 axis = face / 2;
            const float sign = 0 == face % 2 ? 1.0f : -1.0f;
            for ( UInt32 corner=0; corner<4; ++corner, vertex+=8 )
            {
                vertex[ axis ] = sign;
                vertex[ ( axis + 1 ) % 3 ] = corners[ corner ][ 0 ] * sign;
                vertex[ ( axis + 2 ) % 3 ] = corners[ corner ][ 1 ];
                for ( UInt32 c=0; c<3; ++c )
                    vertex[ 3 + c ] = c == axis ? sign : 0.0f;
                vertex[ 6 ] = vertex[ 7 ] = 0.0f;
            }
            const Ogre::uint16 first = (Ogre::uint16) ( face * 4 );
            const Ogre::uint16 order[ 6 ] = { 0, 1, 2, 0, 2, 3 };
            for ( UInt32 i=0; i<6; ++i )
                *index++ = (Ogre::uint16) ( first + order[ i ] );
        }
        Ogre::VertexBufferPackedVec buffers;
        buffers.push_back( vaoManager->createVertexBuffer( elements, vertexCount, Ogre::BT_DEFAULT, vertices, true ) );
        Ogre::IndexBufferPacked* indexBuffer = vaoManager->createIndexBuffer( Ogre::IndexBufferPacked::IT_16BIT, indexCount, Ogre::BT_DEFAULT, indices, true );
        Ogre::VertexArrayObject* vao = vaoManager->createVertexArrayObject( buffers, indexBuffer, Ogre::OT_TRIANGLE_LIST );
        m_mesh = Ogre::MeshManager::getSingleton().createManual( name, Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME );
        Ogre::SubMesh* subMesh = m_mesh->createSubMesh();
        subMesh->mVao[ Ogre::VpNormal ].push_back( vao );
        subMesh->mVao[ Ogre::VpShadow ].push_back( vao );
        const Ogre::Aabb box( Ogre::Vector3::ZERO, Ogre::Vector3::UNIT_SCALE );
        m_mesh->_setBounds( box, false );
        m_mesh->_setBoundingSphereRadius( box.getRadius() );
    }

    CBodies( const CBodies& src );              /**< not implemented */
    CBodies& operator=( const CBodies& src );   /**< not implemented */

    private:

    COgreNextHlmsPbs* m_hlms;
    Ogre::SceneManager* m_sceneManager;
    Ogre::MeshPtr m_mesh;
    TItemMap m_items;
};

/*-------------------------------------------------------------------------*/

namespace {

/** An instance of a cell and the largest edge of its box */
class CSizedInstance
{
    public:

    CSizedInstance( COgreNextInstanceCell* cellOfIt, const Ogre::Matrix4* place, Float32 edge )
        : cell( cellOfIt )
        , transform( place )
        , size( edge )
    {GUCEF_TRACE;}

    /** The largest is the first */
    bool operator<( const CSizedInstance& other ) const { return size > other.size; }

    COgreNextInstanceCell* cell;
    const Ogre::Matrix4* transform;
    Float32 size;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextIndirectLight::COgreNextIndirectLight( void )
    : COgreNextHlmsPassFeature( Order )
    , m_kind( KIND_NONE )
    , m_voxelResolution( 128 )
    , m_probeResolution( 16 )
    , m_range( 64.0f )
    , m_hasSkinnedItems( true )
    , m_isFollowingItems( true )
    , m_instanceLimit( 1024 )
    , m_hlms( GUCEF_NULL )
    , m_sceneManager( GUCEF_NULL )
    , m_voxelizer( GUCEF_NULL )
    , m_lighting( GUCEF_NULL )
    , m_field( GUCEF_NULL )
    , m_ambient( Ogre::ColourValue::Black )
    , m_isInvalid( true )
    , m_isReady( false )
    , m_isCubeAtCamera( false )
    , m_origin( Ogre::Vector3::ZERO )
    , m_size( 0.0f )
    , m_eye( Ogre::Vector3::ZERO )
    , m_skinnedPlaces()
    , m_itemPlaces()
    , m_lastPlaces()
    , m_movingItems()
    , m_sceneItemCount( 0 )
    , m_itemCount( 0 )
    , m_secondsSinceCheck( 0.0f )
    , m_brightestEmission( 0.0f )
    , m_lightValues()
    , m_newLightValues()
    , m_openProbes( 0 )
    , m_bodies( GUCEF_NULL )
    , m_bodyPlaces()
    , m_voxelizeCount( 0 )
    , m_lightCount( 0 )
{GUCEF_TRACE;

    for ( UInt32 c=0; c<3; ++c )
        m_intensity[ c ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

COgreNextIndirectLight::~COgreNextIndirectLight()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextIndirectLight::IsSupported( void )
{GUCEF_TRACE;

    return FindMissing().IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextIndirectLight::LacksReadWriteTextures( void )
{GUCEF_TRACE;

    return FindMissing() == ReadWriteTexturesMissing;
}

/*-------------------------------------------------------------------------*/

void
COgreNextIndirectLight::SetResolution( UInt32 voxels, UInt32 probes )
{GUCEF_TRACE;

    m_voxelResolution = voxels < 32 ? 32 : ( voxels > 256 ? 256 : voxels - voxels % 16 );
    m_probeResolution = 2;
    while ( m_probeResolution < 32 && m_probeResolution * 2 <= probes )
        m_probeResolution *= 2;
}

/*-------------------------------------------------------------------------*/

void
COgreNextIndirectLight::SetRange( Float32 range )
{GUCEF_TRACE;

    if ( range > 0.0f )
        m_range = range;
}

/*-------------------------------------------------------------------------*/

void
COgreNextIndirectLight::SetSkinnedItems( bool areInVoxels )
{GUCEF_TRACE;

    m_isInvalid = m_isInvalid || m_hasSkinnedItems != areInVoxels;
    m_hasSkinnedItems = areInVoxels;
}

/*-------------------------------------------------------------------------*/

void
COgreNextIndirectLight::SetFollowItems( bool areFollowed )
{GUCEF_TRACE;

    m_isInvalid = m_isInvalid || m_isFollowingItems != areFollowed;
    m_isFollowingItems = areFollowed;
}

/*-------------------------------------------------------------------------*/

void
COgreNextIndirectLight::SetInstanceLimit( UInt32 limit )
{GUCEF_TRACE;

    m_isInvalid = m_isInvalid || m_instanceLimit != limit;
    m_instanceLimit = limit;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextIndirectLight::Create( COgreNextHlmsPbs& hlms, Ogre::SceneManager& sceneManager, EKind kind, CORE::CString& problem )
{GUCEF_TRACE;

    Destroy();
    if ( KIND_NONE == kind )
        return true;
    const CORE::CString missing = FindMissing();
    if ( !missing.IsNULLOrEmpty() )
    {
        problem = "there is no " + missing;
        return false;
    }
    m_hlms = &hlms;
    m_sceneManager = &sceneManager;
    m_kind = kind;
    m_isInvalid = true;
    m_voxelizeCount = 0;
    m_lightCount = 0;
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextIndirectLight::Destroy( void )
{GUCEF_TRACE;

    SetActive( false );
    OGRE_DELETE m_field;
    m_field = GUCEF_NULL;
    OGRE_DELETE m_lighting;
    m_lighting = GUCEF_NULL;
    OGRE_DELETE m_voxelizer;
    m_voxelizer = GUCEF_NULL;
    GUCEF_DELETE m_bodies;
    m_bodies = GUCEF_NULL;
    m_bodyPlaces.clear();
    m_hlms = GUCEF_NULL;
    m_sceneManager = GUCEF_NULL;
    m_kind = KIND_NONE;
    m_isReady = false;
    m_itemCount = 0;
    m_openProbes = 0;
    m_lightValues.clear();
    m_skinnedPlaces.clear();
    m_itemPlaces.clear();
    m_lastPlaces.clear();
    m_movingItems.clear();
}

/*-------------------------------------------------------------------------*/

COgreNextIndirectLight::EKind
COgreNextIndirectLight::GetKind( void ) const
{GUCEF_TRACE;

    return m_kind;
}

/*-------------------------------------------------------------------------*/

void
COgreNextIndirectLight::SetIntensity( const Float32 intensity[ 3 ] )
{GUCEF_TRACE;

    for ( UInt32 c=0; c<3; ++c )
        m_intensity[ c ] = intensity[ c ];
}

/*-------------------------------------------------------------------------*/

void
COgreNextIndirectLight::SetAmbient( const Ogre::ColourValue& ambient )
{GUCEF_TRACE;

    m_ambient = ambient;
}

/*-------------------------------------------------------------------------*/

void
COgreNextIndirectLight::Invalidate( void )
{GUCEF_TRACE;

    m_isInvalid = true;
    m_lastPlaces.clear();
    m_movingItems.clear();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextIndirectLight::IsTaken( const Ogre::Item& item ) const
{GUCEF_TRACE;

    if ( item.hasSkeleton() && !m_hasSkinnedItems )
        return false;
    if ( ( item.hasSkeleton() || m_isFollowingItems ) && m_movingItems.end() != m_movingItems.find( item.getId() ) )
        return false;
    return IsForVoxels( *m_hlms, item );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextIndirectLight::HaveSkinnedItemsMoved( void )
{GUCEF_TRACE;

    bool haveMoved = false;
    Ogre::SceneManager::MovableObjectIterator i = m_sceneManager->getMovableObjectIterator( Ogre::ItemFactory::FACTORY_TYPE_NAME );
    while ( !m_skinnedPlaces.empty() && i.hasMoreElements() )
    {
        Ogre::MovableObject* item = i.getNext();
        const TPlaceMap::const_iterator place = m_skinnedPlaces.find( item->getId() );
        if ( m_skinnedPlaces.end() == place )
            continue;
        const Ogre::Aabb box = item->getWorldAabbUpdated();
        if ( ( box.mCenter - place->second ).length() <= 0.25f * box.mHalfSize.length() )
            continue;
        m_movingItems.insert( item->getId() );
        haveMoved = true;
    }
    return haveMoved;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextIndirectLight::IsElsewhere( const Ogre::Item& item, const Ogre::Matrix4& place, const Ogre::Matrix4& previous ) const
{GUCEF_TRACE;

    if ( place == previous )
        return false;
    const Ogre::Aabb box = item.getLocalAabb();
    const Float32 distance = 0.5f * m_size / (Float32) m_voxelResolution;
    for ( UInt32 c=0; c<8; ++c )
    {
        const Ogre::Vector3 corner = box.mCenter + box.mHalfSize * Ogre::Vector3( 0 != ( c & 1 ) ? 1.0f : -1.0f, 0 != ( c & 2 ) ? 1.0f : -1.0f, 0 != ( c & 4 ) ? 1.0f : -1.0f );
        if ( ( place.transformAffine( corner ) - previous.transformAffine( corner ) ).length() >= distance )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextIndirectLight::HaveItemsMoved( void )
{GUCEF_TRACE;

    if ( !m_isFollowingItems || ( m_itemPlaces.empty() && m_movingItems.empty() ) )
        return false;
    bool haveMoved = false;
    const Ogre::Aabb cube( m_origin + Ogre::Vector3( m_size * 0.5f ), Ogre::Vector3( m_size * 0.5f ) );
    Ogre::SceneManager::MovableObjectIterator i = m_sceneManager->getMovableObjectIterator( Ogre::ItemFactory::FACTORY_TYPE_NAME );
    while ( i.hasMoreElements() )
    {
        const Ogre::Item* item = static_cast< const Ogre::Item* >( i.getNext() );
        if ( item->hasSkeleton() || item->isStatic() || !item->isAttached() )
            continue;
        const Ogre::IdType id = item->getId();
        const bool isMoving = m_movingItems.end() != m_movingItems.find( id );
        const TTransformMap::iterator place = m_itemPlaces.find( id );
        if ( !isMoving && m_itemPlaces.end() == place )
            continue;
        const Ogre::Matrix4 transform = item->getParentNode()->_getFullTransformUpdated();
        const TTransformMap::iterator last = m_lastPlaces.find( id );
        if ( !isMoving && !IsElsewhere( *item, transform, place->second ) )
        {
            if ( m_lastPlaces.end() != last )
                m_lastPlaces.erase( last );
            continue;
        }
        if ( !isMoving )
        {
            Ogre::Aabb box = item->getLocalAabb(), previousBox = box;
            box.transformAffine( transform );
            previousBox.transformAffine( place->second );
            if ( !cube.intersects( box ) && !cube.intersects( previousBox ) )
            {
                place->second = transform;
                if ( m_lastPlaces.end() != last )
                    m_lastPlaces.erase( last );
                continue;
            }
        }
        if ( m_lastPlaces.end() == last )
        {
            // it can have been put there at once: the next look tells whether it moves
            m_lastPlaces[ id ] = transform;
            continue;
        }
        if ( !IsElsewhere( *item, transform, last->second ) )
        {
            m_lastPlaces.erase( last );
            m_movingItems.erase( id );
            haveMoved = true;
            continue;
        }
        last->second = transform;
        if ( !isMoving )
        {
            m_movingItems.insert( id );
            haveMoved = true;
        }
    }
    return haveMoved;
}

/*-------------------------------------------------------------------------*/

void
COgreNextIndirectLight::ForgetGoneItems( void )
{GUCEF_TRACE;

    if ( m_movingItems.empty() && m_lastPlaces.empty() )
        return;
    GUCEF::set< Ogre::IdType > movingItems;
    TTransformMap lastPlaces;
    Ogre::SceneManager::MovableObjectIterator i = m_sceneManager->getMovableObjectIterator( Ogre::ItemFactory::FACTORY_TYPE_NAME );
    while ( i.hasMoreElements() )
    {
        const Ogre::IdType id = i.getNext()->getId();
        if ( m_movingItems.end() == m_movingItems.find( id ) )
            continue;
        movingItems.insert( id );
        const TTransformMap::const_iterator last = m_lastPlaces.find( id );
        if ( m_lastPlaces.end() != last )
            lastPlaces[ id ] = last->second;
    }
    m_movingItems.swap( movingItems );
    m_lastPlaces.swap( lastPlaces );
}

/*-------------------------------------------------------------------------*/

void
COgreNextIndirectLight::CollectItems( TItemVector& items, Ogre::Vector3& lowest, Ogre::Vector3& highest )
{GUCEF_TRACE;

    m_brightestEmission = 0.0f;
    TItemVector candidates;
    Ogre::SceneManager::MovableObjectIterator i = m_sceneManager->getMovableObjectIterator( Ogre::ItemFactory::FACTORY_TYPE_NAME );
    bool hasSkinned = false;
    while ( i.hasMoreElements() )
    {
        candidates.push_back( static_cast< Ogre::Item* >( i.getNext() ) );
        hasSkinned = hasSkinned || ( candidates.back()->hasSkeleton() && IsTaken( *candidates.back() ) );
    }
    // the bones have no other way to be brought up to date
    if ( hasSkinned )
        m_sceneManager->updateSceneGraph();
    const COgreNextInstanceCell::TCellVector& cells = COgreNextInstanceCell::GetCells();
    for ( size_t c=0; m_instanceLimit > 0 && c<cells.size(); ++c )
    {
        if ( cells[ c ]->_getManager() == m_sceneManager )
            candidates.push_back( cells[ c ] );
    }
    for ( size_t c=0; c<candidates.size(); ++c )
    {
        Ogre::Item* item = candidates[ c ];
        if ( !IsTaken( *item ) )
            continue;
        const Ogre::Aabb box = item->getWorldAabbUpdated();
        const Ogre::Vector3 low = box.getMinimum(), high = box.getMaximum();
        if ( !box.mCenter.isNaN() && low.x <= high.x && box.mHalfSize.length() < 1e9f )
        {
            if ( items.empty() )
            {
                lowest = low;
                highest = high;
            }
            lowest.makeFloor( low );
            highest.makeCeil( high );
            items.push_back( item );
            for ( size_t s=0; s<item->getNumSubItems(); ++s )
            {
                const Ogre::Vector3 emission = static_cast< const Ogre::HlmsPbsDatablock* >( item->getSubItem( s )->getDatablock() )->getEmissive();
                const Float32 brightest = GetBrightest( Ogre::ColourValue( emission.x, emission.y, emission.z ) );
                m_brightestEmission = brightest > m_brightestEmission ? brightest : m_brightestEmission;
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

size_t
COgreNextIndirectLight::CountItems( void ) const
{GUCEF_TRACE;

    size_t count = 0;
    Ogre::SceneManager::MovableObjectIterator i = m_sceneManager->getMovableObjectIterator( Ogre::ItemFactory::FACTORY_TYPE_NAME );
    while ( i.hasMoreElements() )
    {
        if ( IsTaken( *static_cast< const Ogre::Item* >( i.getNext() ) ) )
            ++count;
    }
    const COgreNextInstanceCell::TCellVector& cells = COgreNextInstanceCell::GetCells();
    for ( size_t c=0; m_instanceLimit > 0 && c<cells.size(); ++c )
    {
        if ( cells[ c ]->_getManager() == m_sceneManager && IsTaken( *cells[ c ] ) )
            count += cells[ c ]->GetInstanceCount();
    }
    return count;
}

/*-------------------------------------------------------------------------*/

void
COgreNextIndirectLight::AddInstances( const TItemVector& items, const Ogre::Aabb& cube )
{GUCEF_TRACE;

    GUCEF::vector< CSizedInstance > instances;
    const Float32 voxel = m_size / (Float32) m_voxelResolution;
    for ( size_t i=0; i<items.size(); ++i )
    {
        COgreNextInstanceCell* cell = dynamic_cast< COgreNextInstanceCell* >( items[ i ] );
        if ( GUCEF_NULL == cell || !cube.intersects( cell->getWorldAabb() ) )
            continue;
        const COgreNextInstanceCell::TMatrixVector& transforms = cell->GetTransforms();
        for ( size_t t=0; t<transforms.size(); ++t )
        {
            Ogre::Aabb box = cell->getMesh()->getAabb();
            box.transformAffine( transforms[ t ] );
            const Float32 size = 2.0f * std::max( box.mHalfSize.x, std::max( box.mHalfSize.y, box.mHalfSize.z ) );
            if ( size >= voxel && cube.intersects( box ) )
                instances.push_back( CSizedInstance( cell, &transforms[ t ], size ) );
        }
    }
    if ( instances.size() > m_instanceLimit )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextIndirectLight: the voxels have the largest " << m_instanceLimit << " of " << (UInt32) instances.size() << " instances" );
        std::stable_sort( instances.begin(), instances.end() );
        instances.erase( instances.begin() + m_instanceLimit, instances.end() );
    }
    for ( size_t i=0; i<instances.size(); ++i )
        AddItemAt( *instances[ i ].cell, *instances[ i ].transform );
    m_itemCount += (UInt32) instances.size();
}

/*-------------------------------------------------------------------------*/

void
COgreNextIndirectLight::AddItemAt( Ogre::Item& item, const Ogre::Matrix4& place )
{GUCEF_TRACE;

    Ogre::Matrix4 bodyPlace;
    Ogre::Item* body = m_bodies->Find( item, place, m_size / (Float32) m_voxelResolution, bodyPlace );
    if ( GUCEF_NULL == body )
    {
        m_voxelizer->addItemAt( &item, &place, false );
        return;
    }
    // the voxelizer keeps the address: there is room for all
    m_bodyPlaces.push_back( bodyPlace );
    m_voxelizer->addItemAt( body, &m_bodyPlaces.back(), false );
}

/*-------------------------------------------------------------------------*/

void
COgreNextIndirectLight::PlaceCube( const Ogre::Vector3& lowest, const Ogre::Vector3& highest, const Ogre::Vector3& eye )
{GUCEF_TRACE;

    const Ogre::Vector3 extent = highest - lowest;
    Float32 size = extent.x > extent.y ? extent.x : extent.y;
    size = extent.z > size ? extent.z : size;
    // two voxels of room on each side for the filter
    size *= 1.0f + 4.0f / (Float32) m_voxelResolution;
    size = size > 1e-3f ? size : 1e-3f;
    m_isCubeAtCamera = size > 2.0f * m_range;
    Ogre::Vector3 centre = ( lowest + highest ) * 0.5f;
    if ( m_isCubeAtCamera )
    {
        size = 2.0f * m_range;
        for ( UInt32 a=0; a<3; ++a )
        {
            if ( extent[ a ] > size )
                centre[ a ] = eye[ a ];
        }
    }
    m_size = size;
    m_eye = eye;
    m_origin = centre - Ogre::Vector3( size * 0.5f );
}

/*-------------------------------------------------------------------------*/

void
COgreNextIndirectLight::Voxelize( const Ogre::Vector3& eye )
{GUCEF_TRACE;

    TItemVector items;
    Ogre::Vector3 lowest, highest;
    m_isInvalid = false;
    m_secondsSinceCheck = 0.0f;
    ForgetGoneItems();
    m_sceneItemCount = CountItems();
    CollectItems( items, lowest, highest );
    m_itemCount = (UInt32) items.size();
    m_isReady = false;
    m_lightValues.clear();
    m_skinnedPlaces.clear();
    m_itemPlaces.clear();
    if ( items.empty() )
        return;
    PlaceCube( lowest, highest, eye );

    if ( GUCEF_NULL == m_voxelizer )
    {
        m_voxelizer = OGRE_NEW Ogre::VctVoxelizer( Ogre::Id::generateNewId< Ogre::VctVoxelizer >(), Ogre::Root::getSingleton().getRenderSystem(), Ogre::Root::getSingleton().getHlmsManager(), true );
        m_voxelizer->setResolution( m_voxelResolution, m_voxelResolution, m_voxelResolution );
    }
    const Ogre::Aabb cube( m_origin + Ogre::Vector3( m_size * 0.5f ), Ogre::Vector3( m_size * 0.5f ) );
    m_itemCount = 0;
    CPosedItems posedItems( *m_sceneManager );
    if ( GUCEF_NULL == m_bodies )
        m_bodies = GUCEF_NEW CBodies( *m_hlms, *m_sceneManager );
    m_bodyPlaces.clear();
    m_bodyPlaces.reserve( items.size() + m_instanceLimit );
    for ( size_t i=0; i<items.size(); ++i )
    {
        if ( GUCEF_NULL != dynamic_cast< COgreNextInstanceCell* >( items[ i ] ) )
            continue;
        if ( m_isFollowingItems && !items[ i ]->hasSkeleton() && !items[ i ]->isStatic() )
            m_itemPlaces[ items[ i ]->getId() ] = items[ i ]->getParentNode()->_getFullTransformUpdated();
        if ( !cube.intersects( items[ i ]->getWorldAabb() ) )
            continue;
        if ( items[ i ]->hasSkeleton() )
        {
            Ogre::Item* posed = posedItems.Add( *items[ i ] );
            if ( GUCEF_NULL == posed )
                continue;
            m_voxelizer->addItemAt( posed, &Ogre::Matrix4::IDENTITY, false );
            m_skinnedPlaces[ items[ i ]->getId() ] = items[ i ]->getWorldAabb().mCenter;
        }
        else
            AddItemAt( *items[ i ], items[ i ]->getParentNode()->_getFullTransformUpdated() );
        ++m_itemCount;
    }
    AddInstances( items, cube );
    if ( 0 == m_itemCount )
        return;
    m_voxelizer->setRegionToVoxelize( false, cube );
    // each voxel looks at all objects of its part of the cube
    const UInt32 parts = m_itemCount > 64 ? 4 : 1;
    m_voxelizer->dividideOctants( parts, parts, parts );
    m_voxelizer->build( m_sceneManager );
    // an Item can be gone before the voxels are made again
    m_voxelizer->removeAllItems();
    ++m_voxelizeCount;

    if ( GUCEF_NULL == m_lighting )
    {
        m_lighting = OGRE_NEW Ogre::VctLighting( Ogre::Id::generateNewId< Ogre::VctLighting >(), m_voxelizer, true );
        m_lighting->setAllowMultipleBounces( true );
    }
    if ( KIND_FIELD == m_kind )
    {
        if ( GUCEF_NULL == m_field )
            m_field = OGRE_NEW Ogre::IrradianceField( Ogre::Root::getSingletonPtr(), m_sceneManager );
        Ogre::IrradianceFieldSettings settings;
        settings.mDepthProbeResolution = 16;
        settings.mIrradianceResolution = 8;
        for ( UInt32 a=0; a<3; ++a )
            settings.mNumProbes[ a ] = m_probeResolution;
        // initialize() moves the grid one cell out: this undoes it, so that each cell of the cube has its probe in the middle
        const Float32 count = (Float32) m_probeResolution;
        const Float32 size = m_size * count / ( count + 2.0f );
        m_field->initialize( settings, m_origin + Ogre::Vector3( m_size * 0.5f / count + size / count ), Ogre::Vector3( size ), m_lighting );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextIndirectLight::ReadLights( TFloatVector& values, Float32& brightest ) const
{GUCEF_TRACE;

    values.clear();
    Float32 sum = 0.0f, brightestLocal = 0.0f;
    const Float32 nearest = 2.0f * m_size / (Float32) m_voxelResolution;
    Ogre::SceneManager::MovableObjectIterator i = m_sceneManager->getMovableObjectIterator( Ogre::LightFactory::FACTORY_TYPE_NAME );
    while ( i.hasMoreElements() )
    {
        Ogre::Light* light = static_cast< Ogre::Light* >( i.getNext() );
        if ( !light->isAttached() || !light->getVisible() )
            continue;
        const Ogre::ColourValue colour = light->getDiffuseColour() * light->getPowerScale();
        const Ogre::Vector3 position = light->getParentNode()->_getDerivedPositionUpdated();
        const Ogre::Quaternion orientation = light->getParentNode()->_getDerivedOrientationUpdated();
        const Ogre::Vector2 size = light->getDerivedRectSize();
        const Ogre::Light::LightTypes type = light->getType();
        const Float32 entries[] = { (Float32) type, colour.r, colour.g, colour.b, position.x, position.y, position.z, orientation.w, orientation.x, orientation.y, orientation.z,
                                    light->getAttenuationRange(), light->getAttenuationLinear(), light->getAttenuationQuadric(), light->getSpotlightInnerAngle().valueRadians(),
                                    light->getSpotlightOuterAngle().valueRadians(), light->getSpotlightFalloff(), size.x, size.y };
        values.insert( values.end(), entries, entries + sizeof( entries ) / sizeof( entries[ 0 ] ) );

        Float32 strength = GetBrightest( colour );
        if ( Ogre::Light::LT_DIRECTIONAL == type )
        {
            sum += strength;
            continue;
        }
        if ( Ogre::Light::LT_POINT == type || Ogre::Light::LT_SPOTLIGHT == type )
            strength /= 0.5f + ( light->getAttenuationLinear() + light->getAttenuationQuadric() * nearest ) * nearest;
        brightestLocal = strength > brightestLocal ? strength : brightestLocal;
    }
    brightest = ( sum + brightestLocal ) / Ogre::Math::PI + m_brightestEmission;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextIndirectLight::Update( const Ogre::Vector3& eye, Float32 deltaSeconds, CORE::CString& problem )
{GUCEF_TRACE;

    if ( KIND_NONE == m_kind )
        return true;
    try
    {
        m_secondsSinceCheck += deltaSeconds > 0.0f ? deltaSeconds : 0.0f;
        bool isFirst = !m_isReady;
        if ( !m_isInvalid && m_secondsSinceCheck >= SecondsBetweenChecks )
        {
            m_secondsSinceCheck = 0.0f;
            const bool haveSkinnedMoved = HaveSkinnedItemsMoved(), haveMoved = HaveItemsMoved();
            m_isInvalid = haveSkinnedMoved || haveMoved || m_sceneItemCount != CountItems();
            for ( UInt32 a=0; a<3 && m_isCubeAtCamera; ++a )
            {
                if ( fabsf( eye[ a ] - m_eye[ a ] ) > m_size * 0.25f )
                    m_isInvalid = true;
            }
        }
        if ( m_isInvalid )
        {
            Voxelize( eye );
            isFirst = true;
        }
        if ( 0 == m_itemCount )
            return true;

        // light that changes while the probes follow the last change waits for them
        if ( 0 == m_openProbes || isFirst )
        {
            Float32 brightest = 0.0f;
            ReadLights( m_newLightValues, brightest );
            if ( isFirst || m_newLightValues != m_lightValues )
            {
                // the voxels hold values up to 1; steps of a factor two keep the scale of the probes that wait
                const Float32 multiplier = brightest > 1e-12f ? powf( 2.0f, -ceilf( log2f( brightest ) ) ) : 1.0f;
                const bool hasNewScale = isFirst || multiplier != m_lighting->getBakingMultiplier();
                m_lighting->setBakingMultiplier( multiplier );
                m_lighting->update( m_sceneManager, 1, 1.0f, false );
                ++m_lightCount;
                m_lightValues.swap( m_newLightValues );
                if ( GUCEF_NULL != m_field )
                {
                    m_field->reset();
                    m_openProbes = m_probeResolution * m_probeResolution * m_probeResolution;
                    if ( hasNewScale )
                    {
                        m_field->update( m_openProbes );
                        m_openProbes = 0;
                    }
                }
                m_isReady = true;
            }
        }
        if ( 0 < m_openProbes )
        {
            const UInt32 count = m_openProbes < ProbesPerFrame ? m_openProbes : ProbesPerFrame;
            m_field->update( count );
            m_openProbes -= count;
        }
        m_lighting->mMultiplier = ( m_intensity[ 0 ] + m_intensity[ 1 ] + m_intensity[ 2 ] ) / 3.0f;
        if ( KIND_VOXEL == m_kind )
            m_lighting->setAmbient( m_ambient, m_ambient );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = e.getFullDescription();
        if ( GUCEF_NULL != m_voxelizer )
            m_voxelizer->removeAllItems();
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextIndirectLight::SetActive( bool isActive )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_hlms )
        return;
    const bool isDrawn = isActive && m_isReady && m_intensity[ 0 ] + m_intensity[ 1 ] + m_intensity[ 2 ] > 0.0f;
    if ( KIND_FIELD == m_kind && GUCEF_NULL != m_field )
    {
        if ( isDrawn )
            m_hlms->setIrradianceField( m_field );
        else
        if ( m_hlms->getIrradianceField() == m_field )
            m_hlms->setIrradianceField( GUCEF_NULL );
    }
    if ( KIND_VOXEL == m_kind && GUCEF_NULL != m_lighting )
    {
        if ( isDrawn )
        {
            m_hlms->setVctFullConeCount( true );
            m_hlms->setVctLighting( m_lighting );
        }
        else
        if ( m_hlms->getVctLighting() == m_lighting )
            m_hlms->setVctLighting( GUCEF_NULL );
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextIndirectLight::IsReady( void ) const
{GUCEF_TRACE;

    return m_isReady;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextIndirectLight::GetVoxelizeCount( void ) const
{GUCEF_TRACE;

    return m_voxelizeCount;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextIndirectLight::GetLightCount( void ) const
{GUCEF_TRACE;

    return m_lightCount;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextIndirectLight::GetItemCount( void ) const
{GUCEF_TRACE;

    return m_itemCount;
}

/*-------------------------------------------------------------------------*/

const Ogre::Vector3&
COgreNextIndirectLight::GetOrigin( void ) const
{GUCEF_TRACE;

    return m_origin;
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextIndirectLight::GetSize( void ) const
{GUCEF_TRACE;

    return m_size;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextIndirectLight::HasField( bool casterPass ) const
{GUCEF_TRACE;

    return !casterPass && GUCEF_NULL != m_field && GUCEF_NULL != m_hlms && m_hlms->getIrradianceField() == m_field;
}

/*-------------------------------------------------------------------------*/

void
COgreNextIndirectLight::SetPassProperties( Ogre::Hlms& hlms, const Ogre::CompositorShadowNode*, bool casterPass, bool, Ogre::SceneManager& )
{GUCEF_TRACE;

    if ( !HasField( casterPass ) )
        return;
    hlms._setProperty( PassFeaturesProperty, 1 );
    hlms._setProperty( "gucef_indirect_light", 1 );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextIndirectLight::GetPassDataSize( const Ogre::CompositorShadowNode*, bool casterPass, bool, Ogre::SceneManager& ) const
{GUCEF_TRACE;

    return HasField( casterPass ) ? 4 * sizeof( Float32 ) : 0;
}

/*-------------------------------------------------------------------------*/

void
COgreNextIndirectLight::WritePassData( const Ogre::CompositorShadowNode*, bool, bool, Ogre::SceneManager&, Float32* data )
{GUCEF_TRACE;

    for ( UInt32 c=0; c<3; ++c )
        data[ c ] = m_intensity[ c ] / m_lighting->getCurrentBakingMultiplier();
    data[ 3 ] = (Float32) m_probeResolution;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
