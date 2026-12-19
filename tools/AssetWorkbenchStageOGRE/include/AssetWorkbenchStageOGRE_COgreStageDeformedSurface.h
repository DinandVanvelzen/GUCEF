/*
 *  AssetWorkbenchStageOGRE: a copy of sub meshes of a model with vertices that are given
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

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEDEFORMEDSURFACE_H
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEDEFORMEDSURFACE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CISTAGEDEFORMEDSURFACE_H
#include "AssetWorkbenchLib_CIStageDeformedSurface.h"
#define ASSETWORKBENCHLIB_CISTAGEDEFORMEDSURFACE_H
#endif /* ASSETWORKBENCHLIB_CISTAGEDEFORMEDSURFACE_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRECLOTHRENDERABLE_H
#include "animpluginOGRE_COgreClothRenderable.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRECLOTHRENDERABLE_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRECLOTHRENDERABLE_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_MACROS_H
#include "AssetWorkbenchStageOGRE_macros.h"
#define ASSETWORKBENCHSTAGEOGRE_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class COgreStageModel;

/**
 *  The deformed surface of a model of the cook target "ogre": an ANIMPLUGINOGRE::COgreClothRenderable on the entity of the model. The model
 *  gives the copy its materials and visibility (COgreStageModel::OnSurfaceChanged()).
 */
class ASSETWORKBENCHSTAGEOGRE_PUBLIC_CPP COgreStageDeformedSurface : public ASSETWORKBENCH::CIStageDeformedSurface
{
    public:

    explicit COgreStageDeformedSurface( COgreStageModel& model );

    virtual ~COgreStageDeformedSurface() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Attach( const TUInt32Vector& subMeshes, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Detach( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsAttached( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetVertexCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Write( const TFloat32Vector& positions, const TFloat32Vector& normals ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Read( TFloat32Vector& positions, TFloat32Vector& normals ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The entity of the copy, NULL while not attached; its sub entities are the sub meshes of GetSubMeshes() in that order */
    Ogre::Entity* GetEntity( void ) const;

    const TUInt32Vector& GetSubMeshes( void ) const;

    private:

    COgreStageDeformedSurface( const COgreStageDeformedSurface& src );
    COgreStageDeformedSurface& operator=( const COgreStageDeformedSurface& src );

    private:

    COgreStageModel& m_model;
    ANIMPLUGINOGRE::COgreClothRenderable m_renderable;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEDEFORMEDSURFACE_H ? */
