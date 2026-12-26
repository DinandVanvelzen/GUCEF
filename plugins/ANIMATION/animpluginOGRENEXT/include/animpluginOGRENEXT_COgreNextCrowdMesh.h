/*
 *  animpluginOGRENEXT: GUCEF plugin joining gucefANIMATION and Ogre-Next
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

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTCROWDMESH_H
#define GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTCROWDMESH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_CCROWDCLIPBAKER_H
#include "animpluginOGRENEXT_CCrowdClipBaker.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_CCROWDCLIPBAKER_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_CCROWDCLIPBAKER_H ? */

#include "OgreMesh2.h"
#include "Math/Simple/OgreAabb.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Makes the mesh that a COgreNextCrowd draws from the meshes of a character. It has their triangles and no skeleton, so that OgreNext makes
 *  no skeleton instance and draws its items instanced, and keeps the bones and weights of the vertices for the shader of the crowd.
 *
 *  All vertices get one layout: the position, the normal with the tangent as a QTangent, the indices of the bones in the skeleton definition, their weights
 *  and the texture coordinates. Colours of vertices are left out. The levels of detail, in one mesh or as meshes of their own, become the levels of the made one.
 */
class GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_CPP COgreNextCrowdMesh
{
    public:

    /** A mesh of a character with the size on the screen below which it is used */
    class GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_CPP CLevel
    {
        public:

        CLevel( void );

        /** 'screenShare' is the part of the picture that the bounding sphere covers when the level starts, as in COgreNextLevelMeshes; not used for the first level */
        CLevel( const Ogre::MeshPtr& mesh, Float32 screenShare );

        const Ogre::MeshPtr& GetMesh( void ) const;

        Float32 GetScreenShare( void ) const;

        private:

        Ogre::MeshPtr m_mesh;
        Float32 m_screenShare;
    };

    typedef GUCEF::vector< CLevel >         TLevelVector;
    typedef GUCEF::vector< Ogre::Aabb >     TBoxVector;

    /**
     *  Makes the mesh 'name'. One level gives the levels of detail that its mesh has, several give the first of each. The meshes have to have the same number of
     *  sub meshes and a skeleton with the bones and the bind pose of that of 'clips'. The bounds are those of all poses of the clips.
     *
     *  'boneBoxes' gets for each bone the box of the vertices that follow it most, in the bind pose; a box of negative size for a bone without any.
     *  An empty pointer with the reason when it cannot be made. The geometry is read back from the render system: not while a frame is drawn
     */
    static Ogre::MeshPtr Create( const CORE::CString& name, const CORE::CString& resourceGroup, const TLevelVector& levels, const CCrowdClipBaker& clips, TBoxVector& boneBoxes, CORE::CString& problem );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRENEXT */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTCROWDMESH_H ? */
