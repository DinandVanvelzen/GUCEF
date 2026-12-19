/*
 *  AssetWorkbenchLib: a copy of sub meshes of a model whose vertices the workbench writes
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

#ifndef ASSETWORKBENCHLIB_CISTAGEDEFORMEDSURFACE_H
#define ASSETWORKBENCHLIB_CISTAGEDEFORMEDSURFACE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A copy of sub meshes of a model that is drawn in their place with the vertices it is given: what a simulated cloth is shown with. The
 *  copy has the materials, the indices and the texture coordinates of the sub meshes; the positions and normals are those of Write(), in the
 *  space of the model, and nothing skins them again. The sub meshes themselves are not drawn while the copy is there. Made by
 *  CIStageModel::GetDeformedSurface() and owned by the model.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CIStageDeformedSurface
{
    public:

    typedef GUCEF::vector< Float32 > TFloat32Vector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    virtual ~CIStageDeformedSurface();

    /** Makes the copy of the sub meshes, their vertices one after the other in this order as CIStageModel::ReadSubMesh() gives them; false with the reason */
    virtual bool Attach( const TUInt32Vector& subMeshes, CORE::CString& problem ) = 0;

    /** Takes the copy away: the sub meshes are drawn again */
    virtual void Detach( void ) = 0;

    virtual bool IsAttached( void ) const = 0;

    /** The vertices of all sub meshes of the copy; 0 while not attached */
    virtual UInt32 GetVertexCount( void ) const = 0;

    /** 3 floats per vertex each; the normals may be empty, then the ones before stay. False for another count. Allocates nothing once it was called */
    virtual bool Write( const TFloat32Vector& positions, const TFloat32Vector& normals ) = 0;

    /** What the vertex buffers hold; the normals are empty for sub meshes without */
    virtual bool Read( TFloat32Vector& positions, TFloat32Vector& normals ) const = 0;

    protected:

    CIStageDeformedSurface( void );

    private:

    CIStageDeformedSurface( const CIStageDeformedSurface& src );
    CIStageDeformedSurface& operator=( const CIStageDeformedSurface& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CISTAGEDEFORMEDSURFACE_H ? */
