/*
 *  AssetWorkbenchLib: effects and particles kept whole in a backend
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

#ifndef ASSETWORKBENCHLIB_CISTAGEEFFECTSFEATURE_H
#define ASSETWORKBENCHLIB_CISTAGEEFFECTSFEATURE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CISTAGEMODEL_H
#include "AssetWorkbenchLib_CIStageModel.h"
#define ASSETWORKBENCHLIB_CISTAGEMODEL_H
#endif /* ASSETWORKBENCHLIB_CISTAGEMODEL_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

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
namespace GUI {
class CWidget;
}

namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CIWorkbenchStage;
class CIStageEffectPreview;
class CIStageParticlePreview;

/**
 *  Effects and particles of a line, kept whole in its backend (the particle part of COgreStageParticlePreview, COgreStageEffectPreview and the engine
 *  part of CEffectLayerForm). A backend without the capability returns NULL from CIWorkbenchStageBackend::GetEffectsFeature().
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CIStageEffectsFeature
{
    public:

    virtual ~CIStageEffectsFeature();

    /** Binds the feature to a stage and to the model effects attach to (NULL for none) */
    virtual bool Initialize( CIWorkbenchStage& stage, CIStageModel* host ) = 0;

    virtual bool LoadLibrary( const CORE::CString& vfsPath ) = 0;

    virtual void GetEffectNames( CORE::CString::StringVector& names ) const = 0;

    virtual bool Play( const CORE::CString& name ) = 0;

    virtual void Stop( void ) = 0;

    /** Advances the effects by 'seconds' */
    virtual void Step( Float32 seconds ) = 0;

    virtual void SetHostPosition( const MATH::CTVector3D< Float32 >& position ) = 0;

    virtual void SetBeamTargetPosition( const MATH::CTVector3D< Float32 >& position ) = 0;

    virtual void GetParticleTemplates( const CORE::CString& group, CORE::CString::StringVector& names ) const = 0;

    virtual bool ShowParticleTemplate( const CORE::CString& name ) = 0;

    virtual void GetStatistics( CORE::CDataNode& statistics ) const = 0;

    /** The content of the effect layer form that needs the engine, made as a child of 'host' */
    virtual GUI::CWidget* CreateLayerForm( GUI::CWidget* host ) = 0;

    /**
     *  The controllers of the Effects and Animator workspaces and of scene particles, made for one stage and given back with the
     *  matching Destroy function. The effect preview is initialized with CIStageEffectPreview::Initialize()
     */
    virtual CIStageEffectPreview* CreateEffectPreview( void ) = 0;
    virtual void DestroyEffectPreview( CIStageEffectPreview* preview ) = 0;
    virtual CIStageParticlePreview* CreateParticlePreview( CIWorkbenchStage& stage ) = 0;
    virtual void DestroyParticlePreview( CIStageParticlePreview* preview ) = 0;

    protected:

    CIStageEffectsFeature( void );

    private:

    CIStageEffectsFeature( const CIStageEffectsFeature& src );
    CIStageEffectsFeature& operator=( const CIStageEffectsFeature& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CISTAGEEFFECTSFEATURE_H ? */
