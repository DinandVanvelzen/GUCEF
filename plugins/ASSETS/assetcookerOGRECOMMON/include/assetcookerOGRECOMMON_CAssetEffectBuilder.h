/*
 *  assetcookerOGRECOMMON: what the cookers of the Ogre lines share: names, script writers and tables without Ogre itself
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CASSETEFFECTBUILDER_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CASSETEFFECTBUILDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_SFX_CEFFECTDEFINITION_H
#include "gucefSFX_CEffectDefinition.h"
#define GUCEF_SFX_CEFFECTDEFINITION_H
#endif /* GUCEF_SFX_CEFFECTDEFINITION_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#include "assetcookerOGRECOMMON_COutputNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#include "assetcookerOGRECOMMON_macros.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The visual effect (.gupvfx) of an asset: a particle, light or ground decal layer per particle system of the scene that plays
 *  on its own, and a gas layer per gas simulation, placed and turned as their nodes are below the root. The Euler angles of a
 *  node are those of the engine the cooker works for, so it gives the function that makes them.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CAssetEffectBuilder
{
    public:

    /** The rotation of a node as the angles of a layer: degrees about X, Y and Z, applied in the order Y, X, Z */
    typedef void (*TNodeRotationFunction)( const MATH::TFloat32Transform3D& transform, MATH::TFloat32Vector3D& degrees );

    /** 'systemCount' is the number of particle systems of the asset */
    CAssetEffectBuilder( const ASSETCONVERTER::CAssetScene& scene      ,
                         ASSETCONVERTER::CConversionReport& report     ,
                         const CORE::CString& reportSource             ,
                         TNodeRotationFunction nodeRotation            ,
                         UInt32 systemCount                            );

    ~CAssetEffectBuilder();

    /**
     *  The particle systems and gas simulations of a sidecar, with the script names of the template and the material of each
     *  system (made with 'names'). 'soundOnly' says which systems draw nothing but play sounds for their particles: their
     *  renderer is set to billboard, as they are simulated with a material that draws nothing
     */
    static void ReadEffectSources( const CORE::CDataNode& sidecar                                               ,
                                   COutputNames& names                                                          ,
                                   const CORE::CString& assetStem                                               ,
                                   const CORE::CString& reportSource                                            ,
                                   ASSETCONVERTER::CConversionReport& report                                    ,
                                   GUCEF::vector< ASSETCONVERTER::CAssetParticleSystem >& particleSystems       ,
                                   CORE::CString::StringVector& templateNames                                   ,
                                   CORE::CString::StringVector& materialNames                                   ,
                                   GUCEF::vector< bool >& soundOnly                                             ,
                                   ASSETCONVERTER::CAssetGasSimulation::TGasSimulationVector& gasSimulations    ,
                                   GUCEF::vector< Int32 >& gasNodes                                             );

    /** Seconds of a particle system in seconds of play: its simulation speed applied */
    static Float32 PlaySeconds( const ASSETCONVERTER::CAssetParticleSystem& system, Float32 seconds );

    /** Whether a system draws itself as particles (a template of the particle script), not as a light or a decal of the effect */
    static bool DrawsParticles( const ASSETCONVERTER::CAssetParticleSystem& system );

    /**
     *  Adds the layer of a system that sits on a node; none for a system that does not play on awake. 'meshes' are those the
     *  particles draw, loaded with the effect; 'materialName' is the material of a decal
     */
    void AddParticleSystem( UInt32 node                                             ,
                            UInt32 system                                           ,
                            const ASSETCONVERTER::CAssetParticleSystem& source      ,
                            const CORE::CString& templateName                       ,
                            const CORE::CString& materialName                       ,
                            const CORE::CString::StringVector& meshes               );

    /** Adds the gas layer of a simulation on a node, after the particle systems it takes its sources from */
    void AddGasSimulation( UInt32 node, const ASSETCONVERTER::CAssetGasSimulation& simulation );

    bool HasLayers( void ) const;

    bool HasGas( void ) const;

    /** The layer of each particle system of the asset, empty for one that has none */
    const CORE::CString::StringVector& GetSystemLayers( void ) const;

    /** Seconds of one play, 0 when the effect loops */
    Float32 GetDuration( void ) const;

    /** The document of the effect under the id; false with the reason in 'problem' */
    bool Serialize( const CORE::CString& id, CORE::CDataNode& document, CORE::CString& problem );

    private:

    static Float32 MeanParticleSize( const ASSETCONVERTER::CAssetParticleSystem& system );

    static MATH::TFloat32LinearColour MeanParticleColour( const ASSETCONVERTER::CAssetParticleSystem& system );

    SFX::SEffectLayer MakeParticleLayer( UInt32 node, const ASSETCONVERTER::CAssetParticleSystem& system, const CORE::CString& templateName );

    SFX::SEffectLayer MakeLightOrDecalLayer( UInt32 node, const ASSETCONVERTER::CAssetParticleSystem& system, const CORE::CString& materialName );

    SFX::SEffectLayer MakeGasLayer( UInt32 node, const ASSETCONVERTER::CAssetGasSimulation& gas );

    CORE::CString MakeLayerName( const CORE::CString& baseName ) const;

    CAssetEffectBuilder( const CAssetEffectBuilder& src );              /**< not implemented */
    CAssetEffectBuilder& operator=( const CAssetEffectBuilder& src );   /**< not implemented */

    private:

    const ASSETCONVERTER::CAssetScene& m_scene;
    ASSETCONVERTER::CConversionReport& m_report;
    CORE::CString m_reportSource;
    TNodeRotationFunction m_rotation;
    SFX::CEffectDefinition m_effect;
    CORE::CString::StringVector m_systemLayers;
    bool m_loops;
    Float32 m_length;
    bool m_hasGas;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CASSETEFFECTBUILDER_H ? */
