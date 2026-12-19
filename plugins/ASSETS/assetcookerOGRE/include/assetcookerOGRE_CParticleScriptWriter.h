/*
 *  assetcookerOGRE: writes Ogre particle scripts of the particle systems of the intermediate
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

#ifndef GUCEF_ASSETCOOKER_OGRE_CPARTICLESCRIPTWRITER_H
#define GUCEF_ASSETCOOKER_OGRE_CPARTICLESCRIPTWRITER_H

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

#ifndef GUCEF_ASSETCOOKER_OGRE_MACROS_H
#include "assetcookerOGRE_macros.h"
#define GUCEF_ASSETCOOKER_OGRE_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Writes the particle systems of an asset as the particle_system templates of one Ogre particle script, for the
 *  ParticleFX plugin of Ogre 14.6.3: the system with its billboard renderer options, an emitter
 *  for the rate and one per burst, and the affectors (LinearForce, ColourInterpolator, Scaler, Rotator,
 *  DirectionRandomiser, DeflectorPlane, TextureAnimator). Where those fall short it writes the affectors of the
 *  OgrePlugin_GucefParticleFX plugin: GucefColourCurve for a colour curve beyond six clamped stages or a random start
 *  colour, GucefSizeCurve for a size curve that is not a line or differs per axis, GucefDrag for drag (also over the
 *  age and by the square of the speed), damping and a velocity limit, GucefVortex for radial and tangential
 *  acceleration, GucefWind for wind and GucefOrbit for the orbit and the radial motion of the positions, and its
 *  renderers gucef_ribbon for a ribbon through the particles and gucef_trail for systems that draw only the trails
 *  of their particles. The simulation speed is baked into
 *  times, rates and speeds.
 *  Every property that Ogre cannot express is reported per system, as an approximation or as skipped.
 */
class GUCEF_ASSETCOOKER_OGRE_EXPORT_CPP CParticleScriptWriter
{
    public:

    /** A colour over the normalised lifetime as at most six stages of Ogre's ColourInterpolator */
    struct SColourStage
    {
        Float32 time;
        Float32 colour[ 4 ];
    };
    typedef GUCEF::vector< SColourStage > TColourStageVector;

    /** What the cook made for one mesh entry of a mesh particle system: the cooked mesh and the material of every submesh of it */
    struct SMeshEntryOutput
    {
        CORE::CString file;                         /**< the resource name of the .mesh; empty: the entry is not written */
        CORE::CString::StringVector materials;      /**< per submesh of the file, the material that draws it per particle */
    };
    typedef GUCEF::vector< SMeshEntryOutput > TMeshOutputVector;

    CParticleScriptWriter( const ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report );

    /** Adds the template of a system with the material it draws with; false when the system draws nothing */
    bool AddSystem( const CORE::CString& templateName, const CORE::CString& materialName, const ASSETCONVERTER::CAssetParticleSystem& system, const TMeshOutputVector* meshOutput = GUCEF_NULL );

    /**
     *  The reference size D of the renderer gucef_mesh: twice the largest distance from the origin of any vertex of the meshes
     *  of the entries after the scale, rotation and pivot of the entry, times the largest random scale of an axis. The particle width of
     *  the system is D times its size factor. 1 for a system without vertices.
     */
    static Float32 GetMeshReferenceSize( const ASSETCONVERTER::CAssetScene& scene, const ASSETCONVERTER::CAssetParticleSystem& system );

    UInt32 GetSystemCount( void ) const;

    const CORE::CString& GetText( void ) const;

    /**
     *  The colour of the particles over their lifetime (start colour, colour and alpha over the lifetime, the
     *  emission brightening and the tint of the renderer) reduced to at most 'maxStages' stages: the largest error
     *  first. 'maxError' receives the largest remaining difference of a channel. False when the colour does not
     *  change over the lifetime (no stages are needed then).
     */
    static bool BuildColourStages( const ASSETCONVERTER::CAssetParticleSystem& system, UInt32 maxStages, TColourStageVector& stages, Float32& maxError );

    /** The colour of the particles at the normalised age, before clamping: the product of the colour terms */
    static void SampleColour( const ASSETCONVERTER::CAssetParticleSystem& system, Float32 time, Float32 rgba[ 4 ] );

    /**
     *  The scale K of the HDR colour of a system: 0 when no colour of the particles has a channel above 1 or the particles do not use
     *  their colour; otherwise the brightest channel of the colour over the lifetime times the brightest start colour, rounded up to 3
     *  significant digits. The script has 'hdr_scale K' on the colour curve and the material has 'gucef_hdr_colour K' then.
     */
    static Float32 GetHdrScale( const ASSETCONVERTER::CAssetParticleSystem& system );

    static CORE::CString FormatNumber( Float32 value );

    private:

    void Line( UInt32 depth, const CORE::CString& text );
    void Approximated( const CORE::CString& message );
    void Skipped( const CORE::CString& message );

    void WriteRenderer( const ASSETCONVERTER::CAssetParticleSystem& system, Float32 speed, Float32& width, Float32& height );
    void WriteMeshRenderer( const ASSETCONVERTER::CAssetParticleSystem& system, Float32 speed );
    void WriteEmitters( const ASSETCONVERTER::CAssetParticleSystem& system, Float32 speed );
    void WriteEmitterBody( const ASSETCONVERTER::CAssetParticleSystem& system, Float32 speed, bool withColour );
    void WriteAffectors( const ASSETCONVERTER::CAssetParticleSystem& system, Float32 speed, Float32 width );
    void ReportUnsupported( const ASSETCONVERTER::CAssetParticleSystem& system );

    private:

    const ASSETCONVERTER::CAssetScene& m_scene;
    ASSETCONVERTER::CConversionReport& m_report;
    CORE::CString m_text;
    CORE::CString m_subject;
    UInt32 m_count;
    const TMeshOutputVector* m_meshOutput;
    bool m_colourAffector;
    bool m_colourCurve;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRE_CPARTICLESCRIPTWRITER_H ? */
