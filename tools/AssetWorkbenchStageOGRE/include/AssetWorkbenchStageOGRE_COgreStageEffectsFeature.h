/*
 *  AssetWorkbenchStageOGRE: the effects and particles of an Ogre line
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

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTSFEATURE_H
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTSFEATURE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CISTAGEEFFECTSFEATURE_H
#include "AssetWorkbenchLib_CIStageEffectsFeature.h"
#define ASSETWORKBENCHLIB_CISTAGEEFFECTSFEATURE_H
#endif /* ASSETWORKBENCHLIB_CISTAGEEFFECTSFEATURE_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_OGRELINE_H
#include "AssetWorkbenchStageOGRE_ogreline.h"
#define ASSETWORKBENCHSTAGEOGRE_OGRELINE_H
#endif /* ASSETWORKBENCHSTAGEOGRE_OGRELINE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {
class CWorkbenchShell;
class CAudioPreview;
class CEffectLayerForm;
}
namespace ASSETWORKBENCHSTAGEOGRE_LINE_NAMESPACE {

class COgreStageParticlePreview;
class COgreStageEffectPreview;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The effects and particles of an Ogre line behind CIStageEffectsFeature: the particle systems of a script
 *  (COgreStageParticlePreview), the effect libraries and their player (COgreStageEffectPreview) and the audio of the special effects
 *  (CAudioPreview), all in the scene of one TStageLineWorkbenchStage. Initialize() with a stage that is not a TStageLineWorkbenchStage fails.
 *  Initialize() with another stage moves the feature to that stage.
 */
class ASSETWORKBENCHSTAGEOGRE_LINE_PUBLIC_CPP COgreStageEffectsFeature : public ASSETWORKBENCH::CIStageEffectsFeature
{
    public:

    COgreStageEffectsFeature( void );

    virtual ~COgreStageEffectsFeature() GUCEF_VIRTUAL_OVERRIDE;

    /** The host model is not used by this line: the effects of the host "character" need the animator of the model view, which the shell connects */
    virtual bool Initialize( ASSETWORKBENCH::CIWorkbenchStage& stage, ASSETWORKBENCH::CIStageModel* host ) GUCEF_VIRTUAL_OVERRIDE;

    /** Reads an effect file (.gupvfx, .gupsfx or .gupafx) and the particle and material scripts next to it */
    virtual bool LoadLibrary( const CORE::CString& vfsPath ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetEffectNames( CORE::CString::StringVector& names ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Play( const CORE::CString& name ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Stop( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** Advances the effects and the particle systems */
    virtual void Step( Float32 seconds ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetHostPosition( const MATH::CTVector3D< Float32 >& position ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetBeamTargetPosition( const MATH::CTVector3D< Float32 >& position ) GUCEF_VIRTUAL_OVERRIDE;

    /** The particle templates Ogre knows: a particle template belongs to no resource group in Ogre, so 'group' only tells where the scripts were parsed from and does not filter */
    virtual void GetParticleTemplates( const CORE::CString& group, CORE::CString::StringVector& names ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Replaces the particle systems of the stage by one system of the template */
    virtual bool ShowParticleTemplate( const CORE::CString& name ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetStatistics( CORE::CDataNode& statistics ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Builds the form of the effect layers in 'host' and returns 'host'; NULL without a shell (SetShell()) or when the form does not build. The feature owns the form */
    virtual GUI::CWidget* CreateLayerForm( GUI::CWidget* host ) GUCEF_VIRTUAL_OVERRIDE;

    virtual ASSETWORKBENCH::CIStageEffectPreview* CreateEffectPreview( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void DestroyEffectPreview( ASSETWORKBENCH::CIStageEffectPreview* preview ) GUCEF_VIRTUAL_OVERRIDE;

    /** A COgreStageParticlePreview of the content node of the stage; NULL for a stage that is not a TStageLineWorkbenchStage */
    virtual ASSETWORKBENCH::CIStageParticlePreview* CreateParticlePreview( ASSETWORKBENCH::CIWorkbenchStage& stage ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void DestroyParticlePreview( ASSETWORKBENCH::CIStageParticlePreview* preview ) GUCEF_VIRTUAL_OVERRIDE;

    /** The shell the layer form edits the effects of (not owned) */
    void SetShell( ASSETWORKBENCH::CWorkbenchShell* shell );

    /** Lets go of everything that was made in the stage when the feature works on it: the backend calls this before it takes the stage away */
    void OnStageGoesAway( const ASSETWORKBENCH::CIWorkbenchStage* stage );

    private:

    COgreStageEffectsFeature( const COgreStageEffectsFeature& src );
    COgreStageEffectsFeature& operator=( const COgreStageEffectsFeature& src );

    void Release( void );

    private:

    TStageLineWorkbenchStage* m_stage;
    ASSETWORKBENCH::CWorkbenchShell* m_shell;
    COgreStageParticlePreview* m_particles;
    ASSETWORKBENCH::CAudioPreview* m_audio;         /**< made before the effect preview, which stops its sounds when it goes */
    COgreStageEffectPreview* m_effect;
    ASSETWORKBENCH::CEffectLayerForm* m_layerForm;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE_LINE_NAMESPACE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEEFFECTSFEATURE_H ? */
