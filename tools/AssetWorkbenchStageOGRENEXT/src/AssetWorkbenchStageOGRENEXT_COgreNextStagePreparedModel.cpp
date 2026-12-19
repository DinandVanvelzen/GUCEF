/*
 *  AssetWorkbenchStageOGRENEXT: the prepared model of the cook target "ogrenext"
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

#include <OgreRoot.h>
#include <OgreException.h>
#include <OgreDataStream.h>
#include <OgreResourceGroupManager.h>
#include <OgreMeshManager.h>
#include <OgreMeshManager2.h>
#include <OgreMesh.h>
#include <OgreMesh2.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "pluginglueOGRENEXT_COgreNextRenderContextScope.h"

#include "AssetWorkbenchStageOGRENEXT_COgreNextStagePreparedModel.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

using namespace ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextStagePreparedModel::COgreNextStagePreparedModel( void )
    : CIStagePreparedModel()
    , m_mesh()
    , m_meshV1()
    , m_isV1( false )
    , m_valid( false )
    , m_problem()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextStagePreparedModel::~COgreNextStagePreparedModel()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
COgreNextStagePreparedModel::IsValid( void ) const
{GUCEF_TRACE;

    return m_valid;
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextStagePreparedModel::GetProblem( void ) const
{GUCEF_TRACE;

    return m_problem;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStagePreparedModel::IsV1MeshFile( const CORE::CString& group, const CORE::CString& name, bool& isV1, CORE::CString& problem )
{GUCEF_TRACE;

    isV1 = false;
    if ( GUCEF_NULL == Ogre::Root::getSingletonPtr() )
    {
        problem = "OgreNext has no Root";
        return false;
    }
    try
    {
        Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
        if ( !groups.resourceExists( group.STL_String(), name.STL_String() ) )
        {
            problem = "the mesh file " + name + " is not in the resource group " + group;
            return false;
        }
        // the file starts with the chunk id of the header (two bytes) and the version text up to the line end
        Ogre::DataStreamPtr stream = groups.openResource( name.STL_String(), group.STL_String(), false );
        char head[ 64 ];
        const size_t read = stream->read( head, sizeof( head ) );
        if ( read < 4 )
        {
            problem = "the mesh file " + name + " is too short to be a mesh";
            return false;
        }
        size_t end = 2;
        while ( end < read && '\n' != head[ end ] )
            ++end;
        const Ogre::String version( head + 2, end - 2 );
        if ( 0 != version.compare( 0, 17, "[MeshSerializer_v" ) )
        {
            problem = "the file " + name + " is no mesh file";
            return false;
        }
        // the v2 formats of OgreNext; the formats of Ogre 1.x and the legacy v1 format that OgreNext writes are read as v1 meshes
        isV1 = !( 0 == version.compare( 0, 20, "[MeshSerializer_v2.1" ) && Ogre::String::npos == version.find( "LEGACYV1" ) );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = e.getDescription().c_str();
        return false;
    }
}

/*-------------------------------------------------------------------------*/

COgreNextStagePreparedModel*
COgreNextStagePreparedModel::Prepare( const CORE::CString& group, const CORE::CString& name, const CAssetLoadControl* control )
{GUCEF_TRACE;

    if ( GUCEF_NULL != control && control->IsCancelled() )
        return GUCEF_NULL;

    COgreNextStagePreparedModel* prepared = GUCEF_NEW COgreNextStagePreparedModel();
    try
    {
        if ( !IsV1MeshFile( group, name, prepared->m_isV1, prepared->m_problem ) )
            return prepared;

        // OgreNext's own split: a mesh that is new is prepared (its file read into memory) here, and loaded on the thread of the renderer
        if ( prepared->m_isV1 )
        {
            Ogre::v1::MeshManager& meshes = Ogre::v1::MeshManager::getSingleton();
            Ogre::v1::MeshPtr existing = meshes.getByName( name.STL_String(), group.STL_String() );
            if ( !existing )
            {
                Ogre::v1::MeshPtr mesh = Ogre::static_pointer_cast< Ogre::v1::Mesh >( meshes.createOrRetrieve( name.STL_String(), group.STL_String(), false, GUCEF_NULL, GUCEF_NULL,
                                                                                                                 Ogre::v1::HardwareBuffer::HBU_STATIC_WRITE_ONLY,
                                                                                                                 Ogre::v1::HardwareBuffer::HBU_STATIC_WRITE_ONLY, true, true ).first );
                mesh->prepare();
                prepared->m_meshV1 = mesh;
            }
        }
        else
        {
            Ogre::MeshManager& meshes = Ogre::MeshManager::getSingleton();
            Ogre::MeshPtr existing = meshes.getByName( name.STL_String(), group.STL_String() );
            if ( !existing )
            {
                Ogre::MeshPtr mesh = Ogre::static_pointer_cast< Ogre::Mesh >( meshes.createOrRetrieve( name.STL_String(), group.STL_String(), false, GUCEF_NULL, GUCEF_NULL,
                                                                                                         Ogre::BT_IMMUTABLE, Ogre::BT_IMMUTABLE, true, true ).first );
                mesh->prepare();
                prepared->m_mesh = mesh;
            }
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
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreNextStagePreparedModel: The model " << name << " cannot be prepared: " << e.getDescription() );
        prepared->m_valid = false;
        prepared->m_problem = e.getDescription().c_str();
        return prepared;
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextStagePreparedModel::IsV1( void ) const
{GUCEF_TRACE;

    return m_isV1;
}

/*-------------------------------------------------------------------------*/

const Ogre::MeshPtr&
COgreNextStagePreparedModel::GetMesh( void ) const
{GUCEF_TRACE;

    return m_mesh;
}

/*-------------------------------------------------------------------------*/

const Ogre::v1::MeshPtr&
COgreNextStagePreparedModel::GetMeshV1( void ) const
{GUCEF_TRACE;

    return m_meshV1;
}

/*-------------------------------------------------------------------------*/

void
COgreNextStagePreparedModel::Take( Ogre::MeshPtr& mesh, Ogre::v1::MeshPtr& meshV1 )
{GUCEF_TRACE;

    mesh = m_mesh;
    meshV1 = m_meshV1;
    m_mesh.reset();
    m_meshV1.reset();
}

/*-------------------------------------------------------------------------*/

void
COgreNextStagePreparedModel::Release( void )
{GUCEF_TRACE;

    if ( ( m_mesh || m_meshV1 ) && GUCEF_NULL != Ogre::Root::getSingletonPtr() )
    {
        try
        {
            PLUGINGLUE::OGRENEXT::COgreNextRenderContextScope contextScope;
            if ( m_mesh )
                Ogre::MeshManager::getSingleton().remove( m_mesh );
            if ( m_meshV1 )
                Ogre::v1::MeshManager::getSingleton().remove( m_meshV1 );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextStagePreparedModel: The prepared mesh cannot be let go of: " << e.getDescription() );
        }
    }
    m_mesh.reset();
    m_meshV1.reset();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
