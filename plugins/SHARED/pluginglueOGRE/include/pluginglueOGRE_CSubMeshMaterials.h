/*
 *  pluginglueOGRE: The materials that replace those of a mesh, with what the triangles of the mesh need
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
#ifndef GUCEF_PLUGINGLUE_OGRE_CSUBMESHMATERIALS_H
#define GUCEF_PLUGINGLUE_OGRE_CSUBMESHMATERIALS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreMaterial.h"

#ifndef GUCEF_CORE_CSTRING_H
#include "CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      FORWARD DECLARATIONS                                                //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace Ogre { class Entity; class SceneNode; }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The states of the shader generator that belong to the vertices of a sub mesh and not to its surface are in its material: the colours of
 *  the vertices as a factor of the base colour (CVertexColourSubRenderState), and the skinning in the vertex program (that of the
 *  generator and CGucefSkinningSubRenderState). A material that replaces the one of the sub mesh does not have them. Adapt() gives a
 *  copy of it that has.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CSubMeshMaterials
{
    public:

    /** The user data of an entity that names a material per sub mesh, separated by ';', "materials". An empty name keeps the material of the mesh */
    static const char* const MaterialListKey;

    /**
     *  The material to use in the place of 'own', the material of the sub mesh: 'replacement' itself when it lacks nothing, else a clone of it
     *  with the states it lacks, which is made once per pair and is in the group of the replacement. A replacement with a
     *  material graph gets no factor of the vertices: a graph reads the vertex colours itself
     */
    static Ogre::MaterialPtr Adapt( const Ogre::MaterialPtr& replacement, const Ogre::Material& own );

    /**
     *  Sets the materials that the user data of the entity lists, and adapts every material of a sub entity that is not the one of its sub mesh.
     *  'problems' gets the names that are no material. Returns the number of sub entities that have another material than before
     */
    static UInt32 Apply( Ogre::Entity& entity, const CORE::CString& group, CORE::CString::StringVector& problems );

    /** Apply() for the entities of the node and of the nodes under it */
    static UInt32 ApplyScene( Ogre::SceneNode& root, const CORE::CString& group, CORE::CString::StringVector& problems );

    private:

    CSubMeshMaterials( void );                                       /**< not implemented */
    CSubMeshMaterials( const CSubMeshMaterials& src );               /**< not implemented */
    CSubMeshMaterials& operator=( const CSubMeshMaterials& src );    /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CSUBMESHMATERIALS_H ? */
