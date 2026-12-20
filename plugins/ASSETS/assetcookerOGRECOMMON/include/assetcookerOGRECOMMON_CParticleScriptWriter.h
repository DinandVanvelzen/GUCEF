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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CPARTICLESCRIPTWRITER_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CPARTICLESCRIPTWRITER_H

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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#include "assetcookerOGRECOMMON_macros.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CPARTICLECOLOURSTAGE_H
#include "assetcookerOGRECOMMON_CParticleColourStage.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CPARTICLECOLOURSTAGE_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CPARTICLECOLOURSTAGE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CPARTICLEMESHENTRYOUTPUT_H
#include "assetcookerOGRECOMMON_CParticleMeshEntryOutput.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CPARTICLEMESHENTRYOUTPUT_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CPARTICLEMESHENTRYOUTPUT_H ? */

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

/** The engine a particle script is written for */
enum EParticleScriptDialect
{
    PARTICLESCRIPTDIALECT_OGRE1 = 0,        /**< Ogre 1.x with ParticleFX and OgrePlugin_GucefParticleFX */
    PARTICLESCRIPTDIALECT_OGRENEXT          /**< OgreNext with ParticleFX and OgreNextPlugin_GucefParticleFX */
};
typedef enum EParticleScriptDialect TParticleScriptDialect;

/*-------------------------------------------------------------------------*/

/**
 *  Writes the particle systems of an asset as the particle_system templates of one Ogre particle script, for the
 *  ParticleFX plugin of Ogre 14.6.3 (the dialect of Ogre 1.x): the system with its billboard renderer options, an emitter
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
 *  A system that emits all the time stops when no camera has seen it for longer than its particles live
 *  (nonvisible_update_timeout). One with bursts goes on: a stop between two of them would leave it without bounds, and what
 *  has no bounds is never seen again.
 *
 *  The dialect of OgreNext differs where OgreNext does better or lacks something:
 *  - a sprite sheet is drawn by the renderer gucef_sprite_sheet, which takes the parameters of the texture animation
 *    (there is no affector TextureAnimator), with the grid as stacks and slices;
 *  - OgreNext renders in linear light: all colours of the script are linear. Colours above 1 are not folded into the
 *    alpha: the colours are divided by GetHdrScale(), which the datablock of the particles multiplies them by;
 *  - a colour over the lifetime is always the curve of the affector GucefColourCurve, which holds it in linear light;
 *  - a size over the lifetime and a random start size are the affector GucefSizeCurve (the scaler of OgreNext has no
 *    scale range);
 *  - mesh particles have no renderer: no template is written.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CParticleScriptWriter
{
    public:

    /** A colour over the normalised lifetime as at most six stages of Ogre's ColourInterpolator */
    typedef GUCEF::vector< CParticleColourStage > TColourStageVector;

    /** What the cook made for the mesh entries of a mesh particle system, in their order */
    typedef GUCEF::vector< CParticleMeshEntryOutput > TMeshOutputVector;

    /** 'reportSource' is the name under which the writer reports: that of the cooker it works for */
    CParticleScriptWriter( const ASSETCONVERTER::CAssetScene& scene                       ,
                           ASSETCONVERTER::CConversionReport& report                      ,
                           const CORE::CString& reportSource                              ,
                           TParticleScriptDialect dialect = PARTICLESCRIPTDIALECT_OGRE1   );

    /**
     *  The part of the particles that the systems that follow keep, 0 to 1: of the quota, the emission rate and the bursts, with one
     *  particle per burst at least. Ribbons and trails keep all, their particles are the shape
     */
    void SetParticleScale( Float32 scale );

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
     *  significant digits. The script of Ogre 1.x has 'hdr_scale K' on the colour curve and the material has
     *  'gucef_hdr_colour K' then. For OgreNext K is the peak in linear light, also for a colour that is constant: the script
     *  holds the colours divided by K and the colour of the datablock is K.
     */
    static Float32 GetHdrScale( const ASSETCONVERTER::CAssetParticleSystem& system, TParticleScriptDialect dialect = PARTICLESCRIPTDIALECT_OGRE1 );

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
    /** Lets the system stop out of view where it can go on from there */
    void WriteTimeout( const ASSETCONVERTER::CAssetParticleSystem& system, Float32 speed );
    void ReportUnsupported( const ASSETCONVERTER::CAssetParticleSystem& system );

    /**
     *  The parameters of the sprite sheet animation, one per line. 'extended' when they are more than the affector
     *  TextureAnimator of Ogre 1.x has. False when all of the particles keep the first cell of the sheet.
     */
    bool GetSheetAnimation( const ASSETCONVERTER::CAssetParticleSystem& system, Float32 speed, GUCEF::vector< CORE::CString >& lines, bool& extended );

    /** A colour as the script of the dialect holds it, from the sRGB encoded colour of the intermediate */
    CORE::CString ColourText( const Float32 rgba[ 4 ] ) const;

    private:

    const ASSETCONVERTER::CAssetScene& m_scene;
    ASSETCONVERTER::CConversionReport& m_report;
    CORE::CString m_reportSource;
    CORE::CString m_text;
    CORE::CString m_subject;
    UInt32 m_count;
    const TMeshOutputVector* m_meshOutput;
    bool m_colourAffector;
    bool m_colourCurve;
    TParticleScriptDialect m_dialect;
    Float32 m_particleScale;
    Float32 m_scale;            /**< the particle scale of the system that is written */
    Float32 m_hdrScale;         /**< OgreNext: what the colours of the system are divided by, 0 when they stay within 1 */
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

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CPARTICLESCRIPTWRITER_H ? */
