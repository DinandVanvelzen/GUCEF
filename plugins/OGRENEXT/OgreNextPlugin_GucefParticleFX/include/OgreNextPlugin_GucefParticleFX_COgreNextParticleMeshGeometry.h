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

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTPARTICLEMESHGEOMETRY_H
#define GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTPARTICLEMESHGEOMETRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#include "OgreMesh2.h"
#include "Vao/OgreVertexArrayObject.h"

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
 *  The vertices of one submesh of a mesh in memory, as numbers: what COgreNextMeshParticleBatch copies per particle. Positions, normals
 *  (also from the quaternions of packed meshes), tangents, colours and every set of texture coordinates are read; the
 *  other elements are not.
 */
class GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_EXPORT_CPP COgreNextParticleMeshGeometry
{
    public:

    typedef GUCEF::vector< float > TFloatVector;
    typedef GUCEF::vector< Ogre::uint32 > TIndexVector;

    COgreNextParticleMeshGeometry( void );

    /** Reads the submesh of the level of detail, or of its last level. False with the reason in the log: no triangles, an unknown vertex format */
    bool Load( const Ogre::Mesh& mesh, Ogre::uint32 subMesh, Ogre::uint32 lod );

    Ogre::uint32 GetVertexCount( void ) const;

    /** Three numbers per vertex */
    const TFloatVector& GetPositions( void ) const;

    /** Three numbers per vertex, empty for a mesh without */
    const TFloatVector& GetNormals( void ) const;

    /** Three numbers and the sign of the bitangent per vertex, empty for a mesh without */
    const TFloatVector& GetTangents( void ) const;

    /** Four numbers per vertex, empty for a mesh without */
    const TFloatVector& GetColours( void ) const;

    /** The numbers of the texture coordinates of an element per vertex, 1 to 4: an element can hold two sets */
    const GUCEF::vector< Ogre::uint32 >& GetTexCoordSizes( void ) const;

    /** The texture coordinates of an element, its size times per vertex */
    const TFloatVector& GetTexCoords( size_t element ) const;

    /** Three per triangle */
    const TIndexVector& GetIndices( void ) const;

    private:

    void Clear( void );

    bool LoadVertices( const Ogre::VertexBufferPacked& buffer, const Ogre::uint8* data );

    private:

    Ogre::uint32 m_vertexCount;
    TFloatVector m_positions;
    TFloatVector m_normals;
    TFloatVector m_tangents;
    TFloatVector m_colours;
    GUCEF::vector< Ogre::uint32 > m_texCoordSizes;
    GUCEF::vector< TFloatVector > m_texCoords;
    TIndexVector m_indices;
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

#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTPARTICLEMESHGEOMETRY_H ? */
