/*
 *  AssetWorkbenchLib: a model in the Ogre 1.x stage backend: the mesh, its entity, materials, level of detail and display modes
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

#include <Ogre.h>
#include <OgreCodec.h>
#include <OgreShaderGenerator.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGECAPTURESCOPE_H
#include "AssetWorkbenchLib_CStageCaptureScope.h"
#define ASSETWORKBENCHLIB_CSTAGECAPTURESCOPE_H
#endif /* ASSETWORKBENCHLIB_CSTAGECAPTURESCOPE_H ? */

#ifndef ASSETWORKBENCHLIB_COGREWORKBENCHMATERIALS_H
#include "AssetWorkbenchLib_COgreWorkbenchMaterials.h"
#define ASSETWORKBENCHLIB_COGREWORKBENCHMATERIALS_H
#endif /* ASSETWORKBENCHLIB_COGREWORKBENCHMATERIALS_H ? */

#ifndef ASSETWORKBENCHLIB_COGREMESHINSPECTOR_H
#include "AssetWorkbenchLib_COgreMeshInspector.h"
#define ASSETWORKBENCHLIB_COGREMESHINSPECTOR_H
#endif /* ASSETWORKBENCHLIB_COGREMESHINSPECTOR_H ? */

#ifndef ASSETWORKBENCHLIB_CMODELVIEW_H
#include "AssetWorkbenchLib_CModelView.h"
#define ASSETWORKBENCHLIB_CMODELVIEW_H
#endif /* ASSETWORKBENCHLIB_CMODELVIEW_H ? */

#include "AssetWorkbenchLib_COgreStageModel.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 MaxMaterialChoices = 300;

/** What an untextured white material is made, so that the lights can shade it: one of a flat white model has no shape to read */
const Float32 UntexturedGrey = 0.78f;

/** The binding of a mesh that holds the names of the materials its loader made */
const char* const LoaderMaterialsBinding = "AssetWorkbenchLoaderMaterials";

/** An entity of any scene manager shows the mesh: another view (the main one while a thumbnail is drawn, a second stage) still uses it */
bool
IsMeshShown( const Ogre::MeshPtr& mesh )
{
    if ( !mesh || GUCEF_NULL == Ogre::Root::getSingletonPtr() )
        return false;
    const Ogre::SceneManagerInstanceMap& sceneManagers = Ogre::Root::getSingleton().getSceneManagers();
    for ( Ogre::SceneManagerInstanceMap::const_iterator m = sceneManagers.begin(); m != sceneManagers.end(); ++m )
    {
        const Ogre::SceneManager::MovableObjectMap& entities = (*m).second->getMovableObjects( Ogre::MOT_ENTITY );
        for ( Ogre::SceneManager::MovableObjectMap::const_iterator e = entities.begin(); e != entities.end(); ++e )
            if ( static_cast< Ogre::Entity* >( (*e).second )->getMesh() == mesh )
                return true;
    }
    return false;
}

/** A mesh read from a file goes from its manager with the skeleton its loader made: a mesh of that name loaded later makes that skeleton again */
void
RemoveMeshAndSkeleton( const Ogre::MeshPtr& mesh )
{
    const Ogre::String skeletonName = mesh->getSkeletonName();
    const Ogre::String groupName = mesh->getGroup();
    Ogre::MeshManager::getSingleton().remove( mesh );
    if ( !skeletonName.empty() && Ogre::SkeletonManager::getSingleton().resourceExists( skeletonName, groupName ) )
        Ogre::SkeletonManager::getSingleton().remove( skeletonName, groupName );
}

GEOMETRY::CTAxisAlignedBox3D< Float32 >
ToBox( const Ogre::AxisAlignedBox& box )
{
    if ( box.isNull() || !box.isFinite() )
        return GEOMETRY::CTAxisAlignedBox3D< Float32 >();
    return GEOMETRY::CTAxisAlignedBox3D< Float32 >( MATH::CTPoint3D< Float32 >( box.getMinimum().x, box.getMinimum().y, box.getMinimum().z ),
                                                    MATH::CTPoint3D< Float32 >( box.getMaximum().x, box.getMaximum().y, box.getMaximum().z ) );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreStageModel::COgreStageModel( CWorkbenchStage& stage )
    : CIStageModel()
    , m_stage( stage )
    , m_mesh()
    , m_entity( GUCEF_NULL )
    , m_node( GUCEF_NULL )
    , m_meshName()
    , m_groupName()
    , m_statistics()
    , m_displayMode( STAGEDISPLAYMODE_SHADED )
    , m_dominantBoneColours( false )
    , m_weights()
    , m_forcedLod( -1 )
    , m_baseMaterials()
    , m_baseMaterialGroups()
    , m_subMeshVisible()
    , m_ownedMaterials()
    , m_meshIsManual( false )
    , m_visible( true )
    , m_geometryBounds()
    , m_partBounds()
    , m_partNames()
    , m_holdNext( false )
    , m_heldMesh()
    , m_heldMeshIsManual( false )
    , m_heldGroup()
    , m_heldMaterials()
    , m_heldTextures()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreStageModel::~COgreStageModel()
{GUCEF_TRACE;

    m_holdNext = false;
    Unload();
    ReleaseHeld();
}

/*-------------------------------------------------------------------------*/

COgreStageModel*
COgreStageModel::From( CIStageModel* model )
{GUCEF_TRACE;

    return dynamic_cast< COgreStageModel* >( model );
}

/*-------------------------------------------------------------------------*/

bool
COgreStageModel::IsEngineAvailable( void )
{GUCEF_TRACE;

    return GUCEF_NULL != Ogre::Root::getSingletonPtr();
}

/*-------------------------------------------------------------------------*/

void
COgreStageModel::SetTransform( const MATH::CTTransform3D< Float32 >& transform )
{GUCEF_TRACE;

    Ogre::SceneNode* content = m_stage.GetContentNode();
    if ( GUCEF_NULL == content )
        return;
    content->setOrientation( Ogre::Quaternion( transform.rotation.w, transform.rotation.x, transform.rotation.y, transform.rotation.z ) );
    content->setPosition( Ogre::Vector3( transform.position.x, transform.position.y, transform.position.z ) );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
COgreStageModel::SetVisible( bool visible )
{GUCEF_TRACE;

    m_visible = visible;
    if ( GUCEF_NULL == m_entity )
        return;
    Ogre::Entity* shown = m_weights.IsAttached() ? m_weights.GetEntity() : m_entity;
    shown->setVisible( visible );
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

bool
COgreStageModel::GetWorldBounds( GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds ) const
{GUCEF_TRACE;

    bounds = GEOMETRY::CTAxisAlignedBox3D< Float32 >();
    if ( GUCEF_NULL == m_entity || GUCEF_NULL == m_node )
        return false;
    const Ogre::AxisAlignedBox& box = m_entity->getWorldBoundingBox( true );
    if ( box.isNull() || !box.isFinite() )
        return false;
    bounds = ToBox( box );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageModel::Load( const CORE::CString& group, const CORE::CString& name, CIStagePreparedModel* prepared, CORE::CString& problem )
{GUCEF_TRACE;

    Unload();
    if ( !m_stage.IsInitialized() )
    {
        problem = "the stage is not initialized";
        return false;
    }

    COgreStagePreparedModel* ogrePrepared = GUCEF_NULL == prepared ? GUCEF_NULL : dynamic_cast< COgreStagePreparedModel* >( prepared );
    if ( GUCEF_NULL != prepared && GUCEF_NULL == ogrePrepared )
    {
        problem = "the prepared model is not one of the Ogre 1.x line";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreStageModel: " << problem );
        return false;
    }
    Ogre::MeshPtr preparedMesh;
    Ogre::Any preparedImport;
    if ( GUCEF_NULL != ogrePrepared && ogrePrepared->IsValid() )
    {
        preparedMesh = ogrePrepared->GetMesh();
        preparedImport = ogrePrepared->GetImport();
    }

    try
    {
        // what the loader makes besides the mesh (the materials of a source model) goes away with it
        GUCEF::set< Ogre::String > materialsBefore;
        {
            Ogre::ResourceManager::ResourceMapIterator materials = Ogre::MaterialManager::getSingleton().getResourceIterator();
            while ( materials.hasMoreElements() )
                materialsBefore.insert( materials.getNext()->getName() );
        }

        // a mesh that the application made itself (a prefab, a converted manual object) is shown as it is; one that was read from a file
        // is read again, as the file may have changed
        Ogre::MeshManager& meshes = Ogre::MeshManager::getSingleton();
        Ogre::MeshPtr existing = meshes.getByName( name.STL_String(), group.STL_String() );
        m_meshIsManual = existing && existing->isManuallyLoaded();
        if ( m_meshIsManual )
            m_mesh = existing;
        else
        if ( existing && existing->isLoaded() && IsMeshShown( existing ) )
        {
            // another view shows it (the main view, while the thumbnail of the open model is drawn): that view keeps its mesh, this one
            // shows the same; the last view that lets go of it takes it out of the manager
            m_mesh = existing;
        }
        else
        {
            // a mesh that was prepared on a thread of a pool is the one that is loaded; any other of that name is taken away, with its skeleton
            const bool isPrepared = existing && preparedMesh == existing;
            if ( existing && !isPrepared )
                RemoveMeshAndSkeleton( existing );
            // with copies of the buffers in memory: the inspection reads the geometry back, which a render system without them
            // (Vulkan) cannot do reliably
            m_mesh = isPrepared ? existing : Ogre::static_pointer_cast< Ogre::Mesh >( meshes.createOrRetrieve( name.STL_String(), group.STL_String(), false, GUCEF_NULL, GUCEF_NULL,
                                                                                                                 Ogre::HBU_GPU_ONLY, Ogre::HBU_GPU_ONLY, true, true ).first );
            if ( preparedImport.has_value() )
                m_mesh->getUserObjectBindings().setUserAny( "_AssimpPrepared", preparedImport );
            m_mesh->load();
            m_mesh->getUserObjectBindings().eraseUserAny( "_AssimpPrepared" );
            if ( GUCEF_NULL != ogrePrepared )
            {
                // what the preparation made is used up
                Ogre::MeshPtr usedMesh;
                Ogre::Any usedImport;
                ogrePrepared->Take( usedMesh, usedImport );
            }
        }
        if ( !m_mesh )
        {
            problem = "there is no mesh";
            return false;
        }

        Ogre::ResourceManager::ResourceMapIterator materialsAfter = Ogre::MaterialManager::getSingleton().getResourceIterator();
        while ( materialsAfter.hasMoreElements() )
        {
            const Ogre::String materialName = materialsAfter.getNext()->getName();
            if ( materialsBefore.find( materialName ) == materialsBefore.end() )
                m_ownedMaterials.push_back( materialName );
        }
        // the materials the loader made are kept with the mesh: a view that shows it too lets go of them when it is the last one
        if ( !m_meshIsManual )
        {
            Ogre::UserObjectBindings& bindings = m_mesh->getUserObjectBindings();
            if ( m_ownedMaterials.empty() && bindings.getUserAny( LoaderMaterialsBinding ).has_value() )
                m_ownedMaterials = Ogre::any_cast< CORE::CString::StringVector >( bindings.getUserAny( LoaderMaterialsBinding ) );
            else
                bindings.setUserAny( LoaderMaterialsBinding, Ogre::Any( m_ownedMaterials ) );
        }

        m_meshName = name;
        m_groupName = group;
        m_entity = m_stage.GetSceneManager()->createEntity( m_mesh );
        m_node = m_stage.GetContentNode()->createChildSceneNode();
        m_node->attachObject( m_entity );
        m_entity->setVisible( m_visible );

        const UInt32 subMeshCount = (UInt32) m_entity->getNumSubEntities();
        m_baseMaterials.clear();
        m_baseMaterialGroups.clear();
        m_subMeshVisible.assign( subMeshCount, true );
        for ( UInt32 i=0; i<subMeshCount; ++i )
        {
            m_baseMaterials.push_back( m_entity->getSubEntity( i )->getMaterialName() );
            m_baseMaterialGroups.push_back( m_entity->getSubEntity( i )->getMaterial() ? m_entity->getSubEntity( i )->getMaterial()->getGroup() : Ogre::String() );
        }

        ApplySourceColourSpace( name, m_baseMaterials, m_baseMaterialGroups );
        RemoveMissingTexturesOfModel();
        COgreMeshInspector::GetStatistics( m_mesh, m_statistics );
        if ( 0 == m_statistics.subMeshCount || 0 == m_statistics.vertexCount )
        {
            // an importer that failed leaves an empty mesh behind (its reason is in the log of Ogre)
            problem = "the model has no geometry: it was not read";
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CModelView: The model " << name << " has no geometry: it was not read" );
            Unload();
            return false;
        }
        // the bounds of the vertices, without the padding Ogre adds to those of the mesh: placement and sizes are exact
        m_partBounds.clear();
        m_partNames.clear();
        if ( !COgreMeshInspector::GetGeometryBounds( m_mesh, m_geometryBounds, &m_partBounds, &m_partNames ) )
            m_geometryBounds = m_mesh->getBounds();

        m_forcedLod = -1;
        m_displayMode = STAGEDISPLAYMODE_SHADED;
        m_stage.SetWireframe( false );
        ApplyMaterials();
        m_stage.MarkDirty();
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = e.getDescription().c_str();
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CModelView: The model " << name << " cannot be loaded: " << e.getDescription() );
        Unload();
        return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreStageModel::LoadBuilt( const ASSETCONVERTER::CAssetScene& scene, const CORE::CDataNode& options, CORE::CString& problem )
{GUCEF_TRACE;

    problem = "the Ogre 1.x stage shows a built model as a mesh of its resource system: it has no loader for a built scene";
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreStageModel::HoldOnUnload( void )
{GUCEF_TRACE;

    m_holdNext = true;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageModel::HasHeld( void ) const
{GUCEF_TRACE;

    return (bool) m_heldMesh;
}

/*-------------------------------------------------------------------------*/

void
COgreStageModel::ReleaseHeld( void )
{GUCEF_TRACE;

    if ( !m_heldMesh )
        return;
    if ( GUCEF_NULL != Ogre::Root::getSingletonPtr() )
    {
        try
        {
            const bool shownElsewhere = IsMeshShown( m_heldMesh ) || m_heldMesh == m_mesh;
            if ( !m_heldMeshIsManual && !shownElsewhere )
                RemoveMeshAndSkeleton( m_heldMesh );
            if ( !shownElsewhere )
            {
                for ( size_t i=0; i<m_heldMaterials.size(); ++i )
                    if ( Ogre::MaterialManager::getSingleton().resourceExists( m_heldMaterials[ i ].STL_String() ) )
                        Ogre::MaterialManager::getSingleton().remove( m_heldMaterials[ i ].STL_String() );
                for ( size_t i=0; i<m_heldTextures.size(); ++i )
                {
                    Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().getByName( m_heldTextures[ i ].STL_String(), m_heldGroup.STL_String() );
                    if ( texture )
                        texture->unload();
                }
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CModelView: The held model cannot be let go of: " << e.getDescription() );
        }
    }
    m_heldMesh.reset();
    m_heldMeshIsManual = false;
    m_heldGroup.Clear();
    m_heldMaterials.clear();
    m_heldTextures.clear();
}

/*-------------------------------------------------------------------------*/

void
COgreStageModel::ApplySourceColourSpace( const CORE::CString& meshName, const CORE::CString::StringVector& baseMaterials, const CORE::CString::StringVector& baseMaterialGroups )
{GUCEF_TRACE;

    static const char* const AppliedBinding = "AssetWorkbench.GammaEncodedFactors";

    const CORE::CString name = meshName.Lowercase();
    if ( !name.EndsWith( ".gltf" ) && !name.EndsWith( ".glb" ) )
        return;
    for ( size_t i=0; i<baseMaterials.size() && i<baseMaterialGroups.size(); ++i )
    {
        Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().getByName( baseMaterials[ i ].STL_String(), baseMaterialGroups[ i ].STL_String() );
        if ( !material || material->getGroup() == Ogre::RGN_INTERNAL || 0 == material->getNumTechniques() || 0 == material->getTechnique( 0 )->getNumPasses() )
            continue;
        Ogre::UserObjectBindings& bindings = material->getTechnique( 0 )->getPass( 0 )->getUserObjectBindings();
        if ( bindings.getUserAny( AppliedBinding ).has_value() )
            continue;
        bindings.setUserAny( AppliedBinding, Ogre::Any( true ) );
        const bool physicallyBased = CWorkbenchStage::IsPhysicallyBased( material );
        for ( unsigned short t=0; t<material->getNumTechniques(); ++t )
        {
            Ogre::Technique* technique = material->getTechnique( t );
            for ( unsigned short p=0; p<technique->getNumPasses(); ++p )
            {
                Ogre::Pass* pass = technique->getPass( p );
                const Ogre::ColourValue factor = pass->getDiffuse();
                const Ogre::ColourValue encoded( powf( std::max( factor.r, 0.0f ), 1.0f / 2.2f ), powf( std::max( factor.g, 0.0f ), 1.0f / 2.2f ),
                                                 powf( std::max( factor.b, 0.0f ), 1.0f / 2.2f ), factor.a );
                pass->setDiffuse( encoded );
                if ( !physicallyBased )
                    pass->setAmbient( Ogre::ColourValue( encoded.r, encoded.g, encoded.b ) );
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
COgreStageModel::ApplySourceColourSpace( void )
{GUCEF_TRACE;

    ApplySourceColourSpace( m_meshName, m_baseMaterials, m_baseMaterialGroups );
}

/*-------------------------------------------------------------------------*/

void
COgreStageModel::RemoveMissingTexturesOfModel( void )
{GUCEF_TRACE;

    RemoveMissingTextures( m_baseMaterials, m_baseMaterialGroups, m_groupName );
}

/*-------------------------------------------------------------------------*/

void
COgreStageModel::RemoveMissingTextures( CORE::CString::StringVector& removed )
{GUCEF_TRACE;

    removed.clear();
    RemoveMissingTexturesOfModel();
}

/*-------------------------------------------------------------------------*/

void
COgreStageModel::RemoveMissingTextures( const CORE::CString::StringVector& baseMaterials, const CORE::CString::StringVector& baseMaterialGroups, const CORE::CString& groupName )
{GUCEF_TRACE;

    // a source model names the pictures its author had on the disk: what is not in the mount is taken off the material, which then
    // shows its own colours, instead of a layer that Ogre fills with its blank texture
    Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
    GUCEF::set< Ogre::String > warned;
    for ( size_t i=0; i<baseMaterials.size(); ++i )
    {
        Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().getByName( baseMaterials[ i ].STL_String(), baseMaterialGroups[ i ].STL_String() );
        if ( !material )
            continue;
        bool removed = false;
        for ( unsigned short t=0; t<material->getNumTechniques(); ++t )
        {
            Ogre::Technique* technique = material->getTechnique( t );
            for ( unsigned short p=0; p<technique->getNumPasses(); ++p )
            {
                Ogre::Pass* pass = technique->getPass( p );
                for ( int u=(int) pass->getNumTextureUnitStates()-1; u>=0; --u )
                {
                    Ogre::TextureUnitState* unit = pass->getTextureUnitState( (unsigned short) u );
                    if ( 0 == unit->getNumFrames() || unit->getTextureName().empty() )
                        continue;
                    const Ogre::String name = unit->getTextureName();
                    // a file of the mount, or a picture that came inside of the model and was made by the loader
                    Ogre::TexturePtr known = Ogre::TextureManager::getSingleton().getByName( name, groupName.STL_String() );
                    if ( groups.resourceExists( groupName.STL_String(), name ) || ( known && known->isLoaded() ) )
                        continue;
                    if ( warned.insert( name ).second )
                        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CModelView: The picture " << name << " of material " << baseMaterials[ i ] << " is not in the mount: the material is shown without it" );
                    pass->removeTextureUnitState( (unsigned short) u );
                    removed = true;
                }
            }
        }
        // the materials of the workbench itself (the one that shows the colours of the vertices) are as they are made, whoever uses them
        if ( material->getGroup() == Ogre::RGN_INTERNAL )
            continue;
        // the colours of the vertices tint a material only when it is asked for (the display mode Vertex colours): a loader turns the tracking
        // on for every mesh that has them, but in a source engine they are masks or data of a shader far more often than a tint, and the
        // source material does not say which. A material that has no picture is white at best: a light grey, so that the lights shade it
        for ( unsigned short t=0; t<material->getNumTechniques(); ++t )
        {
            Ogre::Technique* technique = material->getTechnique( t );
            for ( unsigned short p=0; p<technique->getNumPasses(); ++p )
            {
                Ogre::Pass* pass = technique->getPass( p );
                if ( Ogre::TVC_NONE != pass->getVertexColourTracking() )
                {
                    pass->setVertexColourTracking( Ogre::TVC_NONE );
                    removed = true;
                }
                if ( 0 == pass->getNumTextureUnitStates() && pass->getLightingEnabled() )
                {
                    const Ogre::ColourValue diffuse = pass->getDiffuse();
                    if ( diffuse.r > 0.97f && diffuse.g > 0.97f && diffuse.b > 0.97f )
                    {
                        pass->setDiffuse( Ogre::ColourValue( UntexturedGrey, UntexturedGrey, UntexturedGrey, diffuse.a ) );
                        pass->setAmbient( Ogre::ColourValue( UntexturedGrey, UntexturedGrey, UntexturedGrey ) );
                        removed = true;
                    }
                }
            }
        }
        // the loader told the shader generator which layer is the normal map: with a layer gone that state is wrong, and the generator
        // fails on it when it draws. Without its state it makes the default one for what is left of the material
        if ( removed && GUCEF_NULL != Ogre::RTShader::ShaderGenerator::getSingletonPtr() )
            Ogre::RTShader::ShaderGenerator::getSingleton().removeAllShaderBasedTechniques( *material );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreStageModel::Unload( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != Ogre::Root::getSingletonPtr() && m_stage.IsInitialized() )
    {
        try
        {
            m_weights.Detach();
            if ( GUCEF_NULL != m_entity )
            {
                m_node->detachObject( m_entity );
                m_stage.GetSceneManager()->destroyEntity( m_entity );
                m_stage.GetContentNode()->removeAndDestroyChild( m_node );

                // what is shown next starts from the coordinates of the stage
                m_stage.GetContentNode()->setOrientation( Ogre::Quaternion::IDENTITY );
                m_stage.GetContentNode()->setPosition( Ogre::Vector3::ZERO );
                m_stage.MarkDirty();
            }
            m_entity = GUCEF_NULL;
            m_node = GUCEF_NULL;

            // the mesh, its skeleton and the materials its loader made, and the textures they used are let go of the GPU, unless another
            // view still shows the mesh: the last one to let go of it does that. Held ones wait for ReleaseHeld()
            const bool held = m_holdNext && m_mesh;
            if ( held )
            {
                ReleaseHeld();
                m_heldMesh = m_mesh;
                m_heldMeshIsManual = m_meshIsManual;
                m_heldGroup = m_groupName;
                m_heldMaterials = m_ownedMaterials;
                m_heldTextures = m_statistics.textureNames;
                m_ownedMaterials.clear();
                m_mesh.reset();
            }
            m_holdNext = false;
            const bool shownElsewhere = IsMeshShown( m_mesh );
            if ( m_mesh && !m_meshIsManual && !shownElsewhere )
                RemoveMeshAndSkeleton( m_mesh );
            if ( !shownElsewhere && !held )
            {
                for ( size_t i=0; i<m_ownedMaterials.size(); ++i )
                    if ( Ogre::MaterialManager::getSingleton().resourceExists( m_ownedMaterials[ i ].STL_String() ) )
                        Ogre::MaterialManager::getSingleton().remove( m_ownedMaterials[ i ].STL_String() );
                for ( size_t i=0; i<m_statistics.textureNames.size(); ++i )
                {
                    Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().getByName( m_statistics.textureNames[ i ].STL_String(), m_groupName.STL_String() );
                    if ( texture )
                        texture->unload();
                }
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CModelView: The model cannot be taken out of the stage: " << e.getDescription() );
        }
    }
    m_entity = GUCEF_NULL;
    m_node = GUCEF_NULL;
    m_mesh.reset();
    m_meshName.Clear();
    m_statistics = SMeshStatistics();
    m_baseMaterials.clear();
    m_baseMaterialGroups.clear();
    m_subMeshVisible.clear();
    m_ownedMaterials.clear();
    m_forcedLod = -1;
    m_displayMode = STAGEDISPLAYMODE_SHADED;
    m_geometryBounds.setNull();
    m_partBounds.clear();
    m_partNames.clear();
}

/*-------------------------------------------------------------------------*/

bool
COgreStageModel::IsLoaded( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_entity;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageModel::IsMadeByApplication( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_entity && m_meshIsManual;
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreStageModel::GetSourceDescription( void ) const
{GUCEF_TRACE;

    return m_meshIsManual ? CORE::CString( "made by the workbench" ) : CModelView::GetSourceDescription( m_meshName );
}

/*-------------------------------------------------------------------------*/

void
COgreStageModel::GetStatistics( SMeshStatistics& statistics ) const
{GUCEF_TRACE;

    statistics = m_statistics;
    // what the sub meshes hold is read from the mesh as it is now: a mesh that Ogre unloaded (the resource group that held it was
    // dropped) has no sub meshes any more
    statistics.subMeshVertexCounts.clear();
    statistics.subMeshTriangleCounts.clear();
    if ( !m_mesh )
        return;
    for ( UInt32 i=0; i<(UInt32) m_mesh->getNumSubMeshes(); ++i )
    {
        Ogre::SubMesh* subMesh = m_mesh->getSubMesh( (unsigned short) i );
        const Ogre::VertexData* vertices = COgreMeshInspector::GetVertexData( m_mesh, i );
        statistics.subMeshVertexCounts.push_back( GUCEF_NULL != vertices ? (UInt32) vertices->vertexCount : 0 );
        statistics.subMeshTriangleCounts.push_back( COgreMeshInspector::CountTriangles( subMesh->operationType, (UInt32) subMesh->indexData->indexCount ) );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreStageModel::RefreshMaterialStatistics( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_entity )
        return;
    CORE::CString::StringVector groups( m_baseMaterialGroups );
    for ( size_t i=0; i<groups.size(); ++i )
        if ( groups[ i ].IsNULLOrEmpty() )
            groups[ i ] = m_groupName;
    COgreMeshInspector::GetMaterialStatistics( m_baseMaterials, groups, m_statistics );
}

/*-------------------------------------------------------------------------*/

bool
COgreStageModel::GetGeometryBounds( GEOMETRY::CTAxisAlignedBox3D< Float32 >& bounds,
                                    GUCEF::vector< GEOMETRY::CTAxisAlignedBox3D< Float32 > >* partBounds,
                                    CORE::CString::StringVector* partNames ) const
{GUCEF_TRACE;

    bounds = GEOMETRY::CTAxisAlignedBox3D< Float32 >();
    if ( GUCEF_NULL != partBounds )
    {
        partBounds->clear();
        for ( size_t i=0; i<m_partBounds.size(); ++i )
            partBounds->push_back( ToBox( m_partBounds[ i ] ) );
    }
    if ( GUCEF_NULL != partNames )
        *partNames = m_partNames;
    if ( !m_mesh || m_geometryBounds.isNull() || !m_geometryBounds.isFinite() )
        return false;
    bounds = ToBox( m_geometryBounds );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageModel::ReadSubMesh( UInt32 subMeshIndex, SSubMeshGeometry& geometry ) const
{GUCEF_TRACE;

    return COgreMeshInspector::ReadSubMesh( m_mesh, subMeshIndex, geometry );
}

/*-------------------------------------------------------------------------*/

bool
COgreStageModel::ReadBoneAssignments( UInt32 subMeshIndex, CStageBoneAssignments& assignments ) const
{GUCEF_TRACE;

    assignments = CStageBoneAssignments();
    if ( !m_mesh || subMeshIndex >= m_mesh->getNumSubMeshes() )
        return false;
    Ogre::SubMesh* subMesh = m_mesh->getSubMesh( (unsigned short) subMeshIndex );
    const Ogre::VertexData* vertices = COgreMeshInspector::GetVertexData( m_mesh, subMeshIndex );
    if ( GUCEF_NULL == vertices )
        return false;
    const Ogre::Mesh::VertexBoneAssignmentList& list = subMesh->useSharedVertices ? m_mesh->getBoneAssignments() : subMesh->getBoneAssignments();
    if ( list.empty() )
        return false;

    // the influences per vertex are the most any vertex has
    UInt32 most = 0;
    {
        UInt32 run = 0;
        size_t last = (size_t) -1;
        for ( Ogre::Mesh::VertexBoneAssignmentList::const_iterator i = list.begin(); i != list.end(); ++i )
        {
            run = last == i->second.vertexIndex ? run + 1 : 1;
            last = i->second.vertexIndex;
            most = std::max( most, run );
        }
    }
    assignments.Reset( (UInt32) vertices->vertexCount, most );
    UInt32 run = 0;
    size_t last = (size_t) -1;
    for ( Ogre::Mesh::VertexBoneAssignmentList::const_iterator i = list.begin(); i != list.end(); ++i )
    {
        run = last == i->second.vertexIndex ? run + 1 : 0;
        last = i->second.vertexIndex;
        if ( i->second.vertexIndex < vertices->vertexCount )
            assignments.SetInfluence( (UInt32) i->second.vertexIndex, run, i->second.boneIndex, i->second.weight );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreStageModel::GetSubMeshCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_subMeshVisible.size();
}

/*-------------------------------------------------------------------------*/

void
COgreStageModel::SetSubMeshVisible( UInt32 index, bool visible )
{GUCEF_TRACE;

    if ( index >= m_subMeshVisible.size() )
        return;
    m_subMeshVisible[ index ] = visible;
    ApplyMaterials();
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreStageModel::GetSubMeshMaterial( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_baseMaterials.size() ? m_baseMaterials[ index ] : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageModel::SetSubMeshMaterial( UInt32 index, const CORE::CString& materialName, const CORE::CString& groupName )
{GUCEF_TRACE;

    if ( index >= m_baseMaterials.size() || materialName.IsNULLOrEmpty() )
        return false;

    // in the group asked for, in the group of the mesh, or wherever Ogre finds it
    Ogre::MaterialManager& materials = Ogre::MaterialManager::getSingleton();
    CORE::CString found;
    if ( !groupName.IsNULLOrEmpty() && materials.resourceExists( materialName.STL_String(), groupName.STL_String() ) )
        found = groupName;
    else
    if ( !m_groupName.IsNULLOrEmpty() && materials.resourceExists( materialName.STL_String(), m_groupName.STL_String() ) )
        found = m_groupName;
    else
    if ( materials.resourceExists( materialName.STL_String() ) )
        found = Ogre::ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME;
    else
    if ( !m_baseMaterialGroups[ index ].IsNULLOrEmpty() && materials.resourceExists( materialName.STL_String(), m_baseMaterialGroups[ index ].STL_String() ) )
        found = m_baseMaterialGroups[ index ];
    else
    {
        // the materials of a loader and of scripts are in their own groups: look at the ones the sub meshes have
        for ( size_t i=0; i<m_baseMaterialGroups.size() && found.IsNULLOrEmpty(); ++i )
            if ( !m_baseMaterialGroups[ i ].IsNULLOrEmpty() && materials.resourceExists( materialName.STL_String(), m_baseMaterialGroups[ i ].STL_String() ) )
                found = m_baseMaterialGroups[ i ];
    }
    if ( found.IsNULLOrEmpty() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CModelView: There is no material " << materialName );
        return false;
    }
    m_baseMaterials[ index ] = materialName;
    m_baseMaterialGroups[ index ] = found;
    ApplyMaterials();
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreStageModel::GetMaterialChoices( CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

    names.clear();
    GUCEF::set< CORE::CString > sorted;
    for ( size_t i=0; i<m_baseMaterials.size(); ++i )
        sorted.insert( m_baseMaterials[ i ] );
    Ogre::ResourceManager::ResourceMapIterator materials = Ogre::MaterialManager::getSingleton().getResourceIterator();
    while ( materials.hasMoreElements() && sorted.size() < MaxMaterialChoices )
    {
        const Ogre::String name = materials.getNext()->getName();
        if ( 0 != name.compare( 0, 12, "AssetWorkbench/" ) )
            sorted.insert( name );
    }
    GUCEF::set< CORE::CString >::const_iterator i = sorted.begin();
    while ( i != sorted.end() )
    {
        names.push_back( *i );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreStageModel::ApplyMaterials( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_entity )
        return;
    COgreWorkbenchMaterials::Ensure();
    // the skin weight display stands in for the entity while it is there
    Ogre::Entity* shown = m_weights.IsAttached() ? m_weights.GetEntity() : m_entity;
    const bool weightColours = STAGEDISPLAYMODE_WEIGHT_COLOURS == m_displayMode;
    const bool ownMaterial = STAGEDISPLAYMODE_UV_CHECKER == m_displayMode || STAGEDISPLAYMODE_VERTEX_COLOURS == m_displayMode || weightColours;
    for ( UInt32 i=0; i<(UInt32) shown->getNumSubEntities(); ++i )
    {
        CORE::CString material = i < m_baseMaterials.size() ? m_baseMaterials[ i ] : CORE::CString::Empty;
        if ( weightColours )
            material = m_dominantBoneColours ? COgreWorkbenchMaterials::DominantBoneMaterialName : COgreWorkbenchMaterials::WeightHeatMaterialName;
        else
        if ( STAGEDISPLAYMODE_UV_CHECKER == m_displayMode )
            material = COgreWorkbenchMaterials::UvCheckerMaterialName;
        else
        if ( STAGEDISPLAYMODE_VERTEX_COLOURS == m_displayMode )
            material = COgreWorkbenchMaterials::VertexColoursMaterialName;
        try
        {
            // the workbench's own materials are in the internal group; the others in the group their script or loader gave them
            CORE::CString group = Ogre::ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME;
            if ( ownMaterial )
                group = Ogre::RGN_INTERNAL;
            else
            if ( i < m_baseMaterialGroups.size() && !m_baseMaterialGroups[ i ].IsNULLOrEmpty() )
                group = m_baseMaterialGroups[ i ];
            if ( !material.IsNULLOrEmpty() )
                shown->getSubEntity( i )->setMaterialName( material.STL_String(), group.STL_String() );
            shown->getSubEntity( i )->setVisible( i < m_subMeshVisible.size() ? m_subMeshVisible[ i ] : true );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CModelView: Sub mesh " << i << " cannot take the material " << material << ": " << e.getDescription() );
        }
    }
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

bool
COgreStageModel::SetDisplayMode( EStageDisplayMode mode, CORE::CString& problem )
{GUCEF_TRACE;

    if ( (Int32) mode < 0 || (Int32) mode >= (Int32) STAGEDISPLAYMODE_COUNT )
    {
        problem = "there is no such display mode";
        return false;
    }
    if ( STAGEDISPLAYMODE_WEIGHT_COLOURS == mode && GUCEF_NULL != m_entity )
    {
        if ( !EnsureWeightDisplay( problem ) )
            return false;
    }
    m_displayMode = mode;
    m_stage.SetWireframe( STAGEDISPLAYMODE_WIREFRAME == mode );
    ApplyMaterials();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageModel::SetWeightColours( const CStageVertexColours& colours, CORE::CString& problem )
{GUCEF_TRACE;

    problem = "the weight display of the Ogre 1.x stage computes its colours itself from the weights of the skin";
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreStageModel::SetDominantBoneColours( bool dominant )
{GUCEF_TRACE;

    m_dominantBoneColours = dominant;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageModel::EnsureWeightDisplay( CORE::CString& problem )
{GUCEF_TRACE;

    if ( m_weights.IsAttached() )
        return true;
    if ( GUCEF_NULL == m_entity || GUCEF_NULL == m_node )
    {
        problem = "no model is shown";
        return false;
    }
    COgreWorkbenchMaterials::Ensure();
    if ( !m_weights.Attach( *m_stage.GetSceneManager(), *m_node, *m_entity, problem ) )
        return false;
    if ( !m_visible )
        m_weights.GetEntity()->setVisible( false );
    ApplyMaterials();
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreStageModel::DetachWeightDisplay( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != Ogre::Root::getSingletonPtr() && m_stage.IsInitialized() )
        m_weights.Detach();
}

/*-------------------------------------------------------------------------*/

COgreSkinWeightDisplay&
COgreStageModel::GetWeightDisplay( void )
{GUCEF_TRACE;

    return m_weights;
}

/*-------------------------------------------------------------------------*/

const COgreSkinWeightDisplay&
COgreStageModel::GetWeightDisplay( void ) const
{GUCEF_TRACE;

    return m_weights;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreStageModel::GetLodLevelCount( void ) const
{GUCEF_TRACE;

    return m_mesh ? (UInt32) m_mesh->getNumLodLevels() : 0;
}

/*-------------------------------------------------------------------------*/

void
COgreStageModel::SetForcedLod( Int32 level )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_entity )
        return;
    if ( level < 0 || level >= (Int32) GetLodLevelCount() )
    {
        m_forcedLod = -1;
        CStageCaptureScope::SetMeshLodBias( *m_entity, CStageCaptureScope::SMeshLodBias() );
    }
    else
    {
        m_forcedLod = level;
        CStageCaptureScope::SMeshLodBias bias;
        bias.maxDetailIndex = (UInt16) level;
        bias.minDetailIndex = (UInt16) level;
        CStageCaptureScope::SetMeshLodBias( *m_entity, bias );
    }
    m_stage.MarkDirty();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreStageModel::GetCurrentLod( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_entity ? (UInt32) m_entity->getCurrentLodIndex() : 0;
}

/*-------------------------------------------------------------------------*/

ANIMATION::TSkeletonDefinitionPtr
COgreStageModel::GetSkeletonDefinition( void ) const
{GUCEF_TRACE;

    return ANIMATION::TSkeletonDefinitionPtr();
}

/*-------------------------------------------------------------------------*/

bool
COgreStageModel::ImportClips( ANIMATION::CAnimationClipLibrary& clips, CORE::CString& problem ) const
{GUCEF_TRACE;

    problem = "the clips of the model are imported by the animator of the model view on the entity";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageModel::BindPose( CORE::CString& problem )
{GUCEF_TRACE;

    problem = "the pose of the model is bound by the animator of the model view on the entity";
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreStageModel::UnbindPose( bool resetJoints )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
COgreStageModel::ApplyPose( const ANIMATION::CPose& pose )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageModel::GetJointTransform( UInt32 joint, EStageJointSpace space, MATH::CTTransform3D< Float32 >& transform ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageModel::SetJointTransform( UInt32 joint, EStageJointSpace space, const MATH::CTTransform3D< Float32 >& transform )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreStageModel::ResetJoints( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
COgreStageModel::GetSkinningMatrices( GUCEF::vector< MATH::CTMatrix4D< Float32 > >& offsets ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageModel::AttachToJoint( const CORE::CString& joint, CIStageObject& object, const MATH::CTTransform3D< Float32 >& offset )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

Ogre::Entity*
COgreStageModel::GetEntity( void ) const
{GUCEF_TRACE;

    return m_entity;
}

/*-------------------------------------------------------------------------*/

const Ogre::MeshPtr&
COgreStageModel::GetMesh( void ) const
{GUCEF_TRACE;

    return m_mesh;
}

/*-------------------------------------------------------------------------*/

Ogre::SceneNode*
COgreStageModel::GetNode( void ) const
{GUCEF_TRACE;

    return m_node;
}

/*-------------------------------------------------------------------------*/

bool
COgreStageModel::HasSkeleton( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_entity && m_entity->hasSkeleton();
}

/*-------------------------------------------------------------------------*/

void
COgreStageModel::GetPoseAnimations( CORE::CString::StringVector& names, GUCEF::vector< UInt32 >& lengthsInMs ) const
{GUCEF_TRACE;

    names.clear();
    lengthsInMs.clear();
    if ( GUCEF_NULL == m_entity )
        return;
    const Ogre::MeshPtr& mesh = m_entity->getMesh();
    for ( unsigned short a=0; a<mesh->getNumAnimations(); ++a )
    {
        Ogre::Animation* animation = mesh->getAnimation( a );
        if ( GUCEF_NULL == animation )
            continue;
        bool hasPoses = false;
        const Ogre::Animation::VertexTrackList& tracks = animation->_getVertexTrackList();
        for ( Ogre::Animation::VertexTrackList::const_iterator t = tracks.begin(); t != tracks.end() && !hasPoses; ++t )
            hasPoses = Ogre::VAT_POSE == t->second->getAnimationType();
        if ( !hasPoses )
            continue;
        names.push_back( animation->getName().c_str() );
        lengthsInMs.push_back( (UInt32) ( animation->getLength() * 1000.0f + 0.5f ) );
    }
}

/*-------------------------------------------------------------------------*/

const Ogre::AxisAlignedBox&
COgreStageModel::GetOgreGeometryBounds( void ) const
{GUCEF_TRACE;

    return m_geometryBounds;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
