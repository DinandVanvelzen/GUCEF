/*
 *  assetpluginUNREAL: The meshes of the engine that a particle mesh renderer names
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALENGINEMESHES_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALENGINEMESHES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESH_H
#include "assetpluginUNREAL_CUnrealStaticMesh.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESH_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTATICMESH_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The static meshes of the engine content (object paths below /Engine/) that Niagara mesh renderers name and that no pack
 *  holds. A table of procedural meshes in the source system of static meshes (centimetres, Z up) with the dimensions the
 *  engine documents for them:
 *      /Engine/EngineMeshes/s_cube_1cm_flippednormals   a cube of 1 cm with the normals and the triangles turned inward
 *      /Engine/BasicShapes/Cube|Sphere|Cylinder|Cone|Plane   shapes of 100 cm (the cylinder and the cone along Z, the plane in XY)
 *  Every other engine mesh (the editor meshes, the Niagara default assets) is refused by name: its dimensions are in engine
 *  content that no pack holds and that is not documented.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealEngineMeshes
{
    public:

    /**
     *  The path under which Make() gives the quad of a sprite that is drawn as a mesh: 1 cm by 1 cm in the YZ plane, facing +X, U along +Y,
     *  V down along Z. It is not an engine asset: Make() gives no note for it.
     */
    static CORE::CString GetSpriteQuadPath( void );

    /** Whether the object path is a path of the engine content, or the path of the sprite quad */
    static bool IsEngineMesh( const CORE::CString& objectPath );

    /**
     *  Makes the mesh of the engine path with one level of detail and one material slot. 'note' names what was made (a stand-in
     *  of the engine mesh); 'refusal' says why the path has no mesh when false is returned.
     */
    static bool Make( const CORE::CString& objectPath, CUnrealStaticMesh& mesh, CORE::CString& note, CORE::CString& refusal );

    private:
    CUnrealEngineMeshes( void );        /**< only static members */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALENGINEMESHES_H ? */
