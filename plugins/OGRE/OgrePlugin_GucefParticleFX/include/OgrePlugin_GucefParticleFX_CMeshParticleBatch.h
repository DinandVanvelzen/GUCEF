/*
 *  OgrePlugin_GucefParticleFX: GUCEF particle affectors and renderers for Ogre's ParticleFX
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

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLEBATCH_H
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLEBATCH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#include "Ogre.h"
#include "OgreRenderOperation.h"
#include "OgreSubMesh.h"

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_MACROS_H
#include "OgrePlugin_GucefParticleFX_macros.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_MACROS_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/


/**
 *  The drawing of one submesh of one mesh entry for all the particles that show that entry. The records of the particles
 *  (the 3 x 4 matrix, the sub image rectangle, the colour, optionally the blend values) go to a vertex buffer that
 *  is read per instance, the first free texture coordinate set 't' of the mesh on: t to t+2 the matrix rows, t+3 the
 *  rectangle, t+4 the colour (UBYTE4_NORM), t+5 the blend values. One draw call with numberOfInstances.
 *
 *  When the render system has no instance data the mesh is copied once per particle (the static vertex data and the indices,
 *  grown as particles are added) and the record is repeated for every vertex of a copy; the same material and shaders
 *  serve both. That needs vertex buffers that can be read (a mesh loaded with a shadow buffer) and a list of triangles, lines
 *  or points as operation type; otherwise IsValid() is false.
 */
class GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_EXPORT_CPP CMeshParticleBatch : public Ogre::Renderable
{
    public:

    /** The largest number of texture coordinate sets of a vertex */
    static const unsigned int MaxTexCoordSets = 8;

    /** The first texture coordinate set free in every vertex data of the mesh, at least 1 */
    static unsigned int GetFirstFreeTexCoord( const Ogre::Mesh& mesh );

    /** False when a mesh cannot take the records: it needs 't' + 'recordSets' <= MaxTexCoordSets */
    static bool FitsTexCoords( unsigned int texCoord, bool blend );

    CMeshParticleBatch( const Ogre::MeshPtr& mesh, unsigned int subMesh, unsigned int lod, unsigned int texCoord, bool blend, bool forceCpuExpansion );
    virtual ~CMeshParticleBatch();

    bool IsValid( void ) const;
    bool IsCpuExpanded( void ) const;

    /** The records of the next draw; the particles are added in order */
    void Begin( void );
    void Add( const float rows[ 12 ], const float uvRect[ 4 ], const float blend[ 4 ], unsigned int colour );
    void End( void );

    unsigned int GetInstanceCount( void ) const;
    unsigned int GetVertexCount( void ) const;
    unsigned int GetSubMeshIndex( void ) const;

    void SetMaterialPtr( const Ogre::MaterialPtr& material );

    /** The node of the system, and whether the particles are in its space (otherwise in the world); the centre is in the world */
    void SetSpace( const Ogre::Node* node, bool isLocal );
    void SetViewCentre( const Ogre::Vector3& worldCentre );
    void SetCastShadows( bool castShadows );

    virtual const Ogre::MaterialPtr& getMaterial( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void getRenderOperation( Ogre::RenderOperation& op ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void getWorldTransforms( Ogre::Matrix4* xform ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual Ogre::Real getSquaredViewDepth( const Ogre::Camera* camera ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual const Ogre::LightList& getLights( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool getCastsShadows( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CMeshParticleBatch( const CMeshParticleBatch& src );
    CMeshParticleBatch& operator=( const CMeshParticleBatch& src );

    bool BuildInstanced( const Ogre::RenderOperation& source );
    bool BuildExpanded( const Ogre::RenderOperation& source );
    bool GrowExpansion( unsigned int capacity );
    void EnsureRecordBuffer( unsigned int rows );

    Ogre::MeshPtr m_mesh;
    Ogre::MaterialPtr m_material;
    Ogre::RenderOperation m_operation;
    Ogre::VertexData* m_vertexData;
    Ogre::IndexData* m_indexData;
    Ogre::RenderOperation m_source;
    unsigned int m_subMesh;
    unsigned int m_lod;
    unsigned int m_texCoord;
    bool m_blend;
    bool m_cpu;
    bool m_valid;
    unsigned short m_instanceSource;
    unsigned int m_recordSize;
    unsigned int m_sourceVertexCount;
    unsigned int m_sourceIndexCount;
    unsigned int m_capacity;                    /**< records the buffer holds; with the expansion: the copies of the mesh */
    unsigned int m_count;
    Ogre::HardwareVertexBufferSharedPtr m_recordBuffer;
    GUCEF::vector< UInt8 > m_records;
    const Ogre::Node* m_node;
    bool m_isLocal;
    Ogre::Vector3 m_centre;
    bool m_castShadows;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLEBATCH_H ? */
