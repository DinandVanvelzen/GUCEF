/*
 *  gucefLIGHTBAKE: GUCEF module providing baked lighting: UV atlas generation, path traced lightmaps, light probes and reflection probes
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


#ifndef GUCEF_LIGHTBAKE_CBAKESCENE_H
#define GUCEF_LIGHTBAKE_CBAKESCENE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_LIGHTBAKE_CBAKEMATERIAL_H
#include "gucefLIGHTBAKE_CBakeMaterial.h"
#define GUCEF_LIGHTBAKE_CBAKEMATERIAL_H
#endif /* GUCEF_LIGHTBAKE_CBAKEMATERIAL_H ? */

#ifndef GUCEF_LIGHTBAKE_CBAKEMESH_H
#include "gucefLIGHTBAKE_CBakeMesh.h"
#define GUCEF_LIGHTBAKE_CBAKEMESH_H
#endif /* GUCEF_LIGHTBAKE_CBAKEMESH_H ? */

#ifndef GUCEF_LIGHTBAKE_CBAKELIGHT_H
#include "gucefLIGHTBAKE_CBakeLight.h"
#define GUCEF_LIGHTBAKE_CBAKELIGHT_H
#endif /* GUCEF_LIGHTBAKE_CBAKELIGHT_H ? */

#ifndef GUCEF_LIGHTBAKE_CBAKESKY_H
#include "gucefLIGHTBAKE_CBakeSky.h"
#define GUCEF_LIGHTBAKE_CBAKESKY_H
#endif /* GUCEF_LIGHTBAKE_CBAKESKY_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LIGHTBAKE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The input of a bake: the meshes in world space (units are metres), their materials, the lights and the sky.
 *  Triangles name their material by the index in the material list.
 */
class GUCEF_LIGHTBAKE_PUBLIC_CPP CBakeScene
{
    public:

    CBakeScene( void );

    /** Appends a copy and returns its index */
    UInt32 AddMaterial( const CBakeMaterial& material );
    UInt32 AddMesh( const CBakeMesh& mesh );
    UInt32 AddLight( const CBakeLight& light );

    UInt32 GetMaterialCount( void ) const                                   { return (UInt32) m_materials.size(); }
    UInt32 GetMeshCount( void ) const                                       { return (UInt32) m_meshes.size(); }
    UInt32 GetLightCount( void ) const                                      { return (UInt32) m_lights.size(); }

    const CBakeMaterial& GetMaterial( UInt32 index ) const                  { return m_materials[ index ]; }
    const CBakeMesh& GetMesh( UInt32 index ) const                          { return m_meshes[ index ]; }
    const CBakeLight& GetLight( UInt32 index ) const                        { return m_lights[ index ]; }

    const CBakeSky& GetSky( void ) const                                    { return m_sky; }
    void SetSky( const CBakeSky& sky )                                      { m_sky = sky; }

    /** True when every mesh is valid and every triangle names an existing material */
    bool IsValid( void ) const;

    /** The corners of the box around all vertices; false for a scene without vertices */
    bool GetBounds( TVector3& minCorner, TVector3& maxCorner ) const;

    private:

    GUCEF::vector< CBakeMaterial > m_materials;
    GUCEF::vector< CBakeMesh > m_meshes;
    GUCEF::vector< CBakeLight > m_lights;
    CBakeSky m_sky;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LIGHTBAKE_CBAKESCENE_H ? */
