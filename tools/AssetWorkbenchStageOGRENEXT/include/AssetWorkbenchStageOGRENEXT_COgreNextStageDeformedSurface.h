/*
 *  AssetWorkbenchStageOGRENEXT: a copy of sub meshes of a model with vertices that are given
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

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEDEFORMEDSURFACE_H
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEDEFORMEDSURFACE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgrePrerequisites.h>
#include <OgreMesh2.h>

#ifndef ASSETWORKBENCHLIB_CISTAGEDEFORMEDSURFACE_H
#include "AssetWorkbenchLib_CIStageDeformedSurface.h"
#define ASSETWORKBENCHLIB_CISTAGEDEFORMEDSURFACE_H
#endif /* ASSETWORKBENCHLIB_CISTAGEDEFORMEDSURFACE_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#include "AssetWorkbenchStageOGRENEXT_macros.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class COgreNextStageModel;

/**
 *  The deformed surface of a model of the cook target "ogrenext": an Item on a v2 mesh of its own, without a skeleton, in the scene node of
 *  the model. A vertex has the position, the normal, and the tangent and the first texture coordinates when the sub mesh has them; the
 *  tangent is kept at a right angle to the normal that is written. The buffers keep a copy in memory, so what was written can be read back.
 *  The model gives the copy its datablocks and visibility (COgreNextStageModel::OnSurfaceChanged()).
 */
class ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_CPP COgreNextStageDeformedSurface : public ASSETWORKBENCH::CIStageDeformedSurface
{
    public:

    explicit COgreNextStageDeformedSurface( COgreNextStageModel& model );

    virtual ~COgreNextStageDeformedSurface() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Attach( const TUInt32Vector& subMeshes, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Detach( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsAttached( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetVertexCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Write( const TFloat32Vector& positions, const TFloat32Vector& normals ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Read( TFloat32Vector& positions, TFloat32Vector& normals ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The item of the copy, NULL while not attached; its sub items are the sub meshes of GetSubMeshes() in that order */
    Ogre::Item* GetItem( void ) const;

    const TUInt32Vector& GetSubMeshes( void ) const;

    private:

    COgreNextStageDeformedSurface( const COgreNextStageDeformedSurface& src );
    COgreNextStageDeformedSurface& operator=( const COgreNextStageDeformedSurface& src );

    /** The vertices of one sub mesh of the copy */
    class CPart
    {
        public:

        Ogre::VertexBufferPacked* buffer;
        UInt32 firstVertex;
        UInt32 vertexCount;
        UInt32 stride;              /**< in floats */
        UInt32 tangentOffset;       /**< in floats; 0 without tangents */
        TFloat32Vector records;     /**< the vertices as they are in the buffer */
        TFloat32Vector tangents;    /**< the tangents of the sub mesh, 3 per vertex */
    };

    bool Make( const TUInt32Vector& subMeshes, CORE::CString& problem );

    void Destroy( void );

    private:

    COgreNextStageModel& m_model;
    Ogre::MeshPtr m_mesh;
    Ogre::Item* m_item;
    TUInt32Vector m_subMeshes;
    GUCEF::vector< CPart > m_parts;
    UInt32 m_vertexCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEDEFORMEDSURFACE_H ? */
