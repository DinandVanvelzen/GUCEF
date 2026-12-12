/*
 *  assetpluginUNREAL: Converts a Niagara system into particle systems of the scene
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARASYSTEMCONVERTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARASYSTEMCONVERTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAEMITTERREADER_H
#include "assetpluginUNREAL_CUnrealNiagaraEmitterReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAEMITTERREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARAEMITTERREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H
#include "assetpluginUNREAL_CIUnrealOodleProvider.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

#ifndef GUCEF_AUDIO_CAUDIOFXDEFINITION_H
#include "gucefAUDIO_CAudioFxDefinition.h"
#define GUCEF_AUDIO_CAUDIOFXDEFINITION_H
#endif /* GUCEF_AUDIO_CAUDIOFXDEFINITION_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Converts a Niagara system: a node for the system with a child node per enabled emitter and renderer, each with a
 *  particle system of the scene. The modules of the engine's library that a particle system can express are mapped
 *  (emitter state, spawn rate and bursts, initialize particle, shape locations, velocities, gravity, drag, curl noise,
 *  attraction and vortex forces, scale colour and size, colour, sprite rotation rate, sub UV animation); their inputs
 *  are evaluated through the stack (dynamic inputs, curves, user parameters). What has no counterpart is reported per
 *  emitter. Values are in the units and axes of the source (centimetres, Z up); the normalisation of the scene converts.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealNiagaraSystemConverter
{
    public:

    /**
     *  Adds the system export of the package to the scene; 'rootNode' receives the node of the system. False when the
     *  system cannot be read (the reason is reported). The emitters with the PlayAudio module become sound emitters of
     *  the scene (CAssetSoundEmitter) at the node of the emitter, from its start delay on, each with the audio effect of its
     *  sound (CUnrealSoundConverter::AddToScene, the audio files in 'audioFolder', empty: no sound emitters); a system that
     *  switches its sound off with the user parameter AudioOn gets none.
     */
    static bool AddToScene( CUnrealPackage& package                         ,
                            UInt32 systemExport                             ,
                            const CUnrealObjectPathResolver& resolver       ,
                            ASSETCONVERTER::CAssetScene& scene              ,
                            ASSETCONVERTER::CConversionReport& report       ,
                            UInt32& rootNode                                ,
                            CIUnrealOodleProvider* provider = GUCEF_NULL    ,
                            const CORE::CString& audioFolder = CORE::CString::Empty );

    /**
     *  Maps the modules of an emitter onto a particle system (without the renderer); 'system' holds the system scripts
     *  for the life cycle of emitters that follow the system. 'out' is sized by the sprite size of the particles,
     *  'meshOut' by their mesh scale (for mesh renderers, a mesh taken as 100 centimetres across), 'ribbonOut' by their
     *  ribbon width (for ribbon renderers). The notes receive what is approximated or left out
     */
    static void MapEmitter( const CUnrealNiagaraEmitterReader& emitter         ,
                            const CUnrealNiagaraEmitterReader& system          ,
                            ASSETCONVERTER::CAssetParticleSystem& out          ,
                            ASSETCONVERTER::CAssetParticleSystem& meshOut      ,
                            ASSETCONVERTER::CAssetParticleSystem& ribbonOut    ,
                            CORE::CString::StringVector& notes                 );

    /**
     *  A velocity around an axis (NMS_VortexVelocity: 'amount' centimetres per second, a unit axis in 'vortexAxis') as the
     *  orbit of the particle model: radians per second about the axes of the system, amount / the radius of the spawn
     *  shape of 'out'. A spawn shape without a radius (a point, a box) leaves it out; a note says what happened
     */
    static void ApplyVortexVelocity( const CUnrealNiagaraValue& amount, const CUnrealNiagaraValue& vortexAxis, const CORE::CString& moduleName,
                                     ASSETCONVERTER::CAssetParticleSystem& out, CORE::CString::StringVector& notes );

    /** A sprite size that is 0 at every time is replaced by the default sprite size of Niagara (50 centimetres), with a note */
    static void ApplySpriteSizeDefault( ASSETCONVERTER::CAssetParticleSystem& out, CORE::CString::StringVector& notes );

    /** A value of an input at a system age (seconds) and a fade value of a deactivation fade (0: active); false when not known */
    typedef bool (*TTimeFunction)( void* context, Float32 systemAge, Float32 fade, Float32& value );

    static const Float32 TickSeconds;           /**< 1/60: the update interval the evaluation assumes (Engine.DeltaTime of the reader) */

    /**
     *  Samples function( t, 0 ) at t = k * TickSeconds from 0 to 'horizon' (doubled while the last second still changes, up
     *  to 'maxHorizon') into 'curve': linear keys, collinear ones (within 1e-4) removed, a last key equal to the one before
     *  dropped. 'settled' is false when the value still changes at maxHorizon. False when a sample is not known
     */
    static bool SampleOverSystemAge( TTimeFunction function, void* context, Float32 horizon, Float32 maxHorizon,
                                     AUDIO::TAudioFxCurve& curve, bool& settled );

    /**
     *  The volume factor over the seconds after a stop: r( f ) = function( t, f ) / function( t, 0 ) for f = j/8, j = 0..8,
     *  at the time f * fadeSeconds, simplified as above but with the key at fadeSeconds kept. 'sampleTimes' are the system
     *  ages to compare at (those with a value above 1e-4 count; none: 0). 'separable' is false when r differs between
     *  those times (r of the last one is used). When there is no sound at any of the times the curve holds 1
     */
    static bool SampleAfterStop( TTimeFunction function, void* context, const GUCEF::vector< Float32 >& sampleTimes,
                                 Float32 fadeSeconds, AUDIO::TAudioFxCurve& curve, bool& separable );

    /**
     *  Recognises a module that fades a sound out after the effect stops from the parameters its script reads and writes
     *  ("<name>|<type>"): it reads Engine.Owner.ExecutionState (ENiagaraExecutionState) and Engine.Time (NiagaraFloat),
     *  writes DataInstance.Alive (NiagaraBool) and exactly one Output.Module.<X> (NiagaraFloat), and reads exactly one
     *  Module.<Y> (NiagaraFloat): 'outputName' is X, 'durationInput' is Y
     */
    static bool RecogniseDeactivationFade( const CORE::CString::StringVector& reads, const CORE::CString::StringVector& writes,
                                           CORE::CString& outputName, CORE::CString& durationInput );

    private:

    CUnrealNiagaraSystemConverter( void );    /**< only static members */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALNIAGARASYSTEMCONVERTER_H ? */
