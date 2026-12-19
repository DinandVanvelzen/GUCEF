/*
 *  pluginglueOGRENEXT: the look up tables of the atmosphere of a sky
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKYATMOSPHERE_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKYATMOSPHERE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MATERIAL_CSCENELOOKDEFINITION_H
#include "gucefMATERIAL_CSceneLookDefinition.h"
#define GUCEF_MATERIAL_CSCENELOOKDEFINITION_H
#endif /* GUCEF_MATERIAL_CSCENELOOKDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADTARGETS_H
#include "pluginglueOGRENEXT_COgreNextQuadTargets.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADTARGETS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADTARGETS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The look up tables of the atmosphere of a sky as textures (Hillaire 2020), those of CAtmosphereLuts of pluginglueOGRE: the transmittance to
 *  the top of the atmosphere, the multiple scattering, the sky seen from the height of the camera, and the aerial perspective, which is an
 *  atlas of AerialPerspectiveSlices slices of 32 x 32 texels side by side. The sky and the aerial perspective are per unit of the illuminance
 *  of the sun. MATERIAL::CAtmosphereModel has the same integrals on the CPU.
 *
 *  Update() draws the first two when the atmosphere changed, the others when the sun or the height of the camera did as well.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextSkyAtmosphere
{
    public:

    enum ETable
    {
        TABLE_TRANSMITTANCE = 0,
        TABLE_MULTI_SCATTERING,
        TABLE_SKY_VIEW,
        TABLE_AERIAL_PERSPECTIVE,
        TABLE_COUNT
    };

    static const UInt32 AerialPerspectiveSlices = 32;
    static const Float32 DefaultAerialPerspectiveDistance;      /**< metres: 32000 */
    static const Float32 AltitudeStep;                          /**< metres that the camera has to rise or sink for new tables: 0.5 */

    COgreNextSkyAtmosphere( void );

    ~COgreNextSkyAtmosphere();

    bool Create( Ogre::SceneManager* sceneManager, const MATERIAL::CSceneLookDefinition::SSky& sky, CORE::CString& problem );

    /** Between two frames. 'sunDirection' is towards the sun, 'cameraAltitude' in metres above the ground of the sky */
    bool Update( const Float32 sunDirection[ 3 ], Float32 cameraAltitude, CORE::CString& problem );

    void Destroy( void );

    bool IsCreated( void ) const;

    const MATERIAL::CSceneLookDefinition::SSky& GetAtmosphere( void ) const;

    /** NULL before Create() */
    Ogre::TextureGpu* GetTable( ETable table ) const;

    static void GetTableSize( ETable table, UInt32& width, UInt32& height );

    /** How often the tables for the sun and the camera were drawn since Create() */
    UInt32 GetDrawCount( void ) const;

    /** Gives a program the constants that it needs to read the tables of the last Update() */
    void SetShaderConstants( Ogre::GpuProgramParameters& parameters ) const;

    private:

    COgreNextSkyAtmosphere( const COgreNextSkyAtmosphere& src );              /**< not implemented */
    COgreNextSkyAtmosphere& operator=( const COgreNextSkyAtmosphere& src );   /**< not implemented */

    private:

    MATERIAL::CSceneLookDefinition::SSky m_sky;
    Ogre::TextureGpu* m_tables[ TABLE_COUNT ];
    Ogre::MaterialPtr m_materials[ TABLE_COUNT ];
    COgreNextQuadTargets m_fixedPasses;
    COgreNextQuadTargets m_viewPasses;
    CORE::CString m_name;
    Float32 m_sunDirection[ 3 ];
    Float32 m_altitude;
    UInt32 m_drawCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKYATMOSPHERE_H ? */
