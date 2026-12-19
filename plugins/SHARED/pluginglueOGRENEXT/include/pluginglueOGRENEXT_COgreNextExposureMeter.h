/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTEXPOSUREMETER_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTEXPOSUREMETER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MATERIAL_CLOOKSETTINGS_H
#include "gucefMATERIAL_CLookSettings.h"
#define GUCEF_MATERIAL_CLOOKSETTINGS_H
#endif /* GUCEF_MATERIAL_CLOOKSETTINGS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

#include "OgrePrerequisites.h"
#include "OgreMaterial.h"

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
 *  The automatic exposure of a look, on the GPU: passes of a compositor node take the luminance of the scene, find the EV100 that meters it (the
 *  weighted mean, or the mean between two percentiles of a histogram) and move the exposure of the last frame towards it. The formulas are those
 *  of MATERIAL::CExposureMath and the two modes those of CSceneLook of pluginglueOGRE.
 *
 *  The exposure is in the texture ExposureTextureName of the node for the passes behind it: x the EV100, y the log2 of the metered luminance of
 *  the scene. A texture of this object, which the workspace gets as an external one, keeps it from frame to frame, also when the workspace is
 *  made again. The CPU sees the values some frames later (GetEv100()), without waiting for the GPU.
 *
 *  The textures and materials belong to this object: the workspace goes before it, or before Release(). Use from the thread that renders
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextExposureMeter
{
    public:

    static const char* const ExposureTextureName;       /**< "gucefExposure" */

    COgreNextExposureMeter( void );

    ~COgreNextExposureMeter();

    /** Makes the texture and the materials, under names that start with 'prefix'. False with the reason */
    bool Create( const CORE::CString& prefix, CORE::CString& problem );

    void Release( void );

    bool IsCreated( void ) const;

    /** The texture that the workspace gets as an external one */
    Ogre::TextureGpu* GetHistoryTexture( void ) const;

    void AddTextures( Ogre::CompositorNodeDef& node ) const;

    static UInt32 GetTargetPassCount( void );

    /** 'sceneTexture' is the linear colour of the scene without exposure, 'historyTexture' the name of GetHistoryTexture() in the node */
    void AddPasses( Ogre::CompositorNodeDef& node, const CORE::CString& sceneTexture, const CORE::CString& historyTexture ) const;

    /** The next frame starts at the exposure of the settings, between their limits, and does not adapt */
    void Reset( void );

    /** Before a frame: the settings, and the time since the last one that was drawn */
    void Update( const MATERIAL::CLookSettings& settings, Float32 deltaSeconds );

    /** After a frame was drawn: asks for its values */
    void NoteDrawn( void );

    /** The exposure of the last frame that the CPU knows; false before there is one */
    bool GetEv100( Float32& ev100 ) const;

    /** The luminance of the scene that was metered with it; false before there is one */
    bool GetSceneLuminance( Float32& luminance ) const;

    private:

    enum EPass
    {
        PASS_LUMINANCE = 0,
        PASS_ADAPT,
        PASS_KEEP,
        PASS_COUNT
    };

    CORE::CString GetMaterialName( Int32 pass ) const;

    COgreNextExposureMeter( const COgreNextExposureMeter& src );               /**< not implemented */
    COgreNextExposureMeter& operator=( const COgreNextExposureMeter& src );    /**< not implemented */

    private:

    CORE::CString m_prefix;                 /**< empty while there are no materials */
    Ogre::MaterialPtr m_materials[ PASS_COUNT ];
    Ogre::TextureGpu* m_history;
    Ogre::AsyncTextureTicket* m_ticket;
    bool m_isTicketPending;
    bool m_isReset;                         /**< the next frame starts anew */
    Float32 m_ev100;
    Float32 m_log2Luminance;
    bool m_hasEv100;
    bool m_hasLuminance;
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTEXPOSUREMETER_H ? */
