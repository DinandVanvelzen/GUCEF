/*
 *  AssetWorkbenchStageOGRE: the pool-thread part of loading a model on the Ogre 1.x stage backend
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

#include <Ogre.h>
#include <OgreCodec.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#include "AssetWorkbenchLib_CAssetTypeResolver.h"
#define ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#endif /* ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H ? */

#include "AssetWorkbenchStageOGRE_COgreStagePreparedModel.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

using namespace ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreStagePreparedModel::COgreStagePreparedModel( void )
    : CIStagePreparedModel()
    , m_assimp()
    , m_mesh()
    , m_valid( false )
    , m_problem()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreStagePreparedModel::~COgreStagePreparedModel()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
COgreStagePreparedModel::IsValid( void ) const
{GUCEF_TRACE;

    return m_valid;
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreStagePreparedModel::GetProblem( void ) const
{GUCEF_TRACE;

    return m_problem;
}

/*-------------------------------------------------------------------------*/

COgreStagePreparedModel*
COgreStagePreparedModel::Prepare( const CORE::CString& group, const CORE::CString& name, const CAssetLoadControl* control )
{GUCEF_TRACE;

    COgreStagePreparedModel* prepared = GUCEF_NEW COgreStagePreparedModel();
    try
    {
        // a source model: the import by the codec, the part that takes the time. The codec has a prepare mode that touches no Ogre object
        const CORE::CString extension = CAssetTypeResolver::GetExtension( name ).Lowercase();
        Ogre::Codec* codec = "mesh" != extension ? Ogre::Codec::getCodec( extension.STL_String() ) : GUCEF_NULL;
        if ( GUCEF_NULL != codec )
        {
            Ogre::DataStreamPtr raw = Ogre::ResourceGroupManager::getSingleton().openResource( name.STL_String(), group.STL_String() );
            Ogre::DataStreamPtr data( OGRE_NEW Ogre::MemoryDataStream( name.STL_String(), raw ) );
            if ( GUCEF_NULL != control && control->IsCancelled() )
            {
                GUCEF_DELETE prepared;
                return GUCEF_NULL;
            }
            prepared->m_assimp = Ogre::Any( group.STL_String() );
            codec->decode( data, Ogre::Any( &prepared->m_assimp ) );
            // a codec that has no prepare mode leaves the group name in it: the plain load does everything then
            if ( !prepared->m_assimp.has_value() || GUCEF_NULL != Ogre::any_cast< Ogre::String >( &prepared->m_assimp ) )
                prepared->m_assimp = Ogre::Any();
            if ( GUCEF_NULL != control && control->IsCancelled() )
            {
                GUCEF_DELETE prepared;
                return GUCEF_NULL;
            }
        }

        // Ogre's own split: a mesh that is new is prepared (its file read into memory) here, and loaded on the thread of the renderer
        Ogre::MeshManager& meshes = Ogre::MeshManager::getSingleton();
        if ( !meshes.getByName( name.STL_String(), group.STL_String() ) )
        {
            Ogre::MeshPtr mesh = Ogre::static_pointer_cast< Ogre::Mesh >( meshes.createOrRetrieve( name.STL_String(), group.STL_String(), false, GUCEF_NULL, GUCEF_NULL,
                                                                                                      Ogre::HBU_GPU_ONLY, Ogre::HBU_GPU_ONLY, true, true ).first );
            mesh->prepare();
            prepared->m_mesh = mesh;
        }
        if ( GUCEF_NULL != control && control->IsCancelled() )
        {
            // what was prepared in the mesh manager is let go of when the caller gives the object back with DiscardPrepared()
            prepared->m_problem = "cancelled";
            return prepared;
        }
        prepared->m_valid = true;
        return prepared;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreStagePreparedModel: The model " << name << " cannot be prepared: " << e.getDescription() );
        prepared->m_valid = false;
        prepared->m_problem = e.getDescription().c_str();
        return prepared;
    }
}

/*-------------------------------------------------------------------------*/

const Ogre::MeshPtr&
COgreStagePreparedModel::GetMesh( void ) const
{GUCEF_TRACE;

    return m_mesh;
}

/*-------------------------------------------------------------------------*/

bool
COgreStagePreparedModel::HasImport( void ) const
{GUCEF_TRACE;

    return m_assimp.has_value();
}

/*-------------------------------------------------------------------------*/

const Ogre::Any&
COgreStagePreparedModel::GetImport( void ) const
{GUCEF_TRACE;

    return m_assimp;
}

/*-------------------------------------------------------------------------*/

void
COgreStagePreparedModel::Take( Ogre::MeshPtr& mesh, Ogre::Any& import )
{GUCEF_TRACE;

    mesh = m_mesh;
    import = m_assimp;
    m_mesh.reset();
    m_assimp = Ogre::Any();
    m_valid = false;
}

/*-------------------------------------------------------------------------*/

void
COgreStagePreparedModel::Release( void )
{GUCEF_TRACE;

    try
    {
        if ( m_mesh && !m_mesh->isLoaded() && GUCEF_NULL != Ogre::MeshManager::getSingletonPtr() )
            Ogre::MeshManager::getSingleton().remove( m_mesh );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreStagePreparedModel: A prepared mesh cannot be let go of: " << e.getDescription() );
    }
    m_mesh.reset();
    m_assimp = Ogre::Any();
    m_valid = false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
