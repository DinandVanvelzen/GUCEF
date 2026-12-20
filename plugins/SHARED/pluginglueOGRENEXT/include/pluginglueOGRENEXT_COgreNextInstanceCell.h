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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCECELL_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCECELL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreItem.h"
#include "OgreMatrix4.h"

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A group of near instances of one mesh as one object of the scene. OgreNext culls it, limits its distance and chooses its level of detail as
 *  a whole, for the picture and for shadow maps, and its render queue has each part of the mesh once per instance. These entries are of one mesh and one
 *  material, so they become instanced draws; COgreNextHlmsPbs gives each of them the transform of the next instance.
 *
 *  Against an Item per instance this saves the node, the object and the sub items of each instance, and the work of the scene manager on
 *  them. What it cannot have per instance: a level of detail (it is that of the near side of the group), a skeleton, the weights of poses, a
 *  lightmap, a record of the object data.
 *
 *  Only datablocks of COgreNextHlmsPbs: another HLMS draws all entries at the node.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextInstanceCell : public Ogre::Item
{
    public:

    /** The bit of Renderable::mCustomParameter that the parts of a cell have; the highest one is that of planar reflections */
    static const Ogre::uint8 RenderableFlag = 0x40;

    typedef GUCEF::vector< Ogre::Matrix4 >  TMatrixVector;

    /** 'transforms' are those in the world; the node that the cell is attached to has to stay at the identity. The mesh has no skeleton and no poses */
    COgreNextInstanceCell( Ogre::SceneManager& sceneManager, const Ogre::MeshPtr& mesh, const TMatrixVector& transforms );

    virtual ~COgreNextInstanceCell() GUCEF_VIRTUAL_OVERRIDE;

    /** Whether a mesh can be drawn as cells */
    static bool IsSuitable( const Ogre::Mesh& mesh );

    UInt32 GetInstanceCount( void ) const;

    /** The transforms of the instances in the world */
    const TMatrixVector& GetTransforms( void ) const;

    typedef GUCEF::vector< COgreNextInstanceCell* >  TCellVector;

    /** The cells of all scene managers: they are not among the Items of their scene manager */
    static const TCellVector& GetCells( void );

    virtual const Ogre::String& getMovableType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Gives the node of a cell the transform of the next instance of a part while a draw is written, and then its own back */
    class CPlacement
    {
        public:

        CPlacement( const Ogre::MovableObject& cell, const Ogre::Renderable& part );

        ~CPlacement();

        private:

        CPlacement( const CPlacement& src );              /**< not implemented */
        CPlacement& operator=( const CPlacement& src );   /**< not implemented */

        Ogre::Matrix4* m_transform;
    };

    private:

    /** Fills the list of the render queue again after the mesh was loaded again */
    virtual void loadingComplete( Ogre::Resource* resource ) GUCEF_VIRTUAL_OVERRIDE;

    void AddInstancesToQueue( void );

    COgreNextInstanceCell( const COgreNextInstanceCell& src );              /**< not implemented */
    COgreNextInstanceCell& operator=( const COgreNextInstanceCell& src );   /**< not implemented */

    private:

    TMatrixVector m_transforms;
    mutable GUCEF::vector< UInt32 > m_next;     /**< per part the instance of its next entry. A pass draws all entries of a part, so it starts at 0 again */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTINSTANCECELL_H ? */
