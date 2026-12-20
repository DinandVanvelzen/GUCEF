/*
 *  OgreNextPlugin_GucefParticleFX: OgreNext plugin with the particle affectors and renderers of GUCEF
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

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTMESHPARTICLEBATCH_H
#define GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTMESHPARTICLEBATCH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#include "OgreRenderable.h"
#include "OgreRenderOperation.h"
#include "OgreColourValue.h"
#include "OgreNode.h"

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLETRANSFORM_H
#include "OgrePlugin_GucefParticleFX_CMeshParticleTransform.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLETRANSFORM_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLETRANSFORM_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTPARTICLEMESHGEOMETRY_H
#include "OgreNextPlugin_GucefParticleFX_COgreNextParticleMeshGeometry.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTPARTICLEMESHGEOMETRY_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTPARTICLEMESHGEOMETRY_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_MACROS_H
#include "OgreNextPlugin_GucefParticleFX_macros.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_MACROS_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_MACROS_H ? */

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
 *  The drawing of one submesh of a mesh entry for all the particles that show that entry: its vertices once per particle, moved by the
 *  matrix of the particle, in one vertex buffer and one draw. The colour of the particle, times that of the
 *  vertex, is the colour of the vertices, which the HLMS of pluginglueOGRENEXT multiplies the diffuse of a datablock with; the frame
 *  of the sprite sheet moves the first two texture coordinates.
 */
class GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_EXPORT_CPP COgreNextMeshParticleBatch : public Ogre::Renderable
{
    public:

    COgreNextMeshParticleBatch( void );

    virtual ~COgreNextMeshParticleBatch() GUCEF_VIRTUAL_OVERRIDE;

    /** Takes the submesh of the mesh; false when it cannot be read */
    bool Load( const Ogre::Mesh& mesh, Ogre::uint32 subMesh, Ogre::uint32 lod );

    /** The particles of the next draw, in order. The matrix of a particle takes a vertex to the space of the node */
    void Begin( Ogre::Node* node );
    void Add( const SMeshParticleResult& particle, const Ogre::ColourValue& colour );

    /** Writes the vertices; false when there is nothing to draw */
    bool End( void );

    Ogre::uint32 GetParticleCount( void ) const;

    const COgreNextParticleMeshGeometry& GetGeometry( void ) const;

    /** The floats of a vertex, and those of all vertices of the last draw: position, normal, tangent, colour, texture coordinates */
    Ogre::uint32 GetVertexSize( void ) const;
    const GUCEF::vector< float >& GetVertices( void ) const;

    /** The indices of all particles of the last draw */
    const GUCEF::vector< Ogre::uint32 >& GetIndices( void ) const;

    virtual void getRenderOperation( Ogre::v1::RenderOperation& op, bool casterPass ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void getWorldTransforms( Ogre::Matrix4* xform ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const Ogre::LightList& getLights( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreNextMeshParticleBatch( const COgreNextMeshParticleBatch& src );              /**< not implemented */
    COgreNextMeshParticleBatch& operator=( const COgreNextMeshParticleBatch& src );   /**< not implemented */

    void Grow( Ogre::uint32 particleCount );

    private:

    COgreNextParticleMeshGeometry m_geometry;
    Ogre::v1::VertexData* m_vertexData;
    Ogre::v1::IndexData* m_indexData;
    Ogre::Node* m_node;
    Ogre::uint32 m_vertexSize;      /**< in floats */
    Ogre::uint32 m_particleCount;
    Ogre::uint32 m_capacity;        /**< the particles that the buffers hold */
    GUCEF::vector< float > m_vertices;
    GUCEF::vector< Ogre::uint32 > m_indices;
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

#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTMESHPARTICLEBATCH_H ? */
