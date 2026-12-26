/*
 *  pluginglueOGRE: The bloom pass of the scene look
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENELOOKBLOOM_H
#define GUCEF_PLUGINGLUE_OGRE_CSCENELOOKBLOOM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreCompositorInstance.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

#ifndef GUCEF_MATERIAL_CLOOKSETTINGS_H
#include "gucefMATERIAL_CLookSettings.h"
#define GUCEF_MATERIAL_CLOOKSETTINGS_H
#endif /* GUCEF_MATERIAL_CLOOKSETTINGS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The bloom of the scene look: the compositor GucefSceneLook/Bloom (data/GucefBloom.compositor) that CSceneLook puts before its
 *  high dynamic range compositor. The scene (the colour of the objects times the exposure, in a 16 bit float target) goes through
 *    1. a prefilter at half size: the bright part of every texel, scene x saturate( ( luminance - threshold ) x 0.5 ) with the luminance
 *       0.3 r + 0.59 g + 0.11 b (the bloom setup of Unreal; a threshold of -1 or less: every texel counts fully),
 *    2. a pyramid of 6 levels (1/2 to 1/64 of the size): every level is the 13 tap filter of Jimenez over the previous one,
 *    3. a way back up: level k = lerp( down k, tent( level k + 1 ), scatter ), the tent being the 3 x 3 filter 1 2 1 / 2 4 2 / 1 2 1 of
 *       the coarser level, so a scatter of 0 gives the half size bloom alone and a scatter of 1 the widest,
 *    4. the sum: scene + intensity x tint x level 0.
 *  With a threshold of 1 or more and a scene that does not exceed 1 nothing is added: the scene is passed on as it is.
 *
 *  The settings are those of the MATERIAL::CLookSettings that the owner (CSceneLook) keeps: the listener reads them each frame, the owner
 *  hands over the address once. bloomKernel 1 (convolution with a kernel texture, Unreal's convolution bloom) is not drawn: the
 *  standard bloom is, and a warning says so once.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CSceneLookBloom : public Ogre::CompositorInstance::Listener
{
    public:

    /** The identifiers of the passes of the compositor that carry parameters */
    enum EPassId
    {
        PASSID_PREFILTER = 1,
        PASSID_UP        = 2,
        PASSID_COMPOSITE = 3
    };

    /** The name of the compositor: "GucefSceneLook/Bloom" */
    static const char* GetCompositorName( void );

    /** The number of levels of the pyramid, the half size one included */
    static const UInt32 LevelCount = 6;

    CSceneLookBloom( void );
    virtual ~CSceneLookBloom();

    /**
     *  Makes this the listener of the instance of the compositor GucefSceneLook/Bloom. The settings must outlive the instance.
     *  An instance that was removed from its chain must not be passed to Detach(): drop it with Release().
     */
    void Attach( Ogre::CompositorInstance* instance, const MATERIAL::CLookSettings* settings );

    /**
     *  A factor of the scene for an owner that did not apply the exposure to the colours of the objects: the prefilter sees scene x
     *  exposure and the output is scene x exposure plus the bloom. 1 by default: the scene is exposed already (CSceneLook).
     */
    void SetExposure( Float32 exposure );
    Float32 GetExposure( void ) const;

    /** Takes the listener out of the instance it is attached to */
    void Detach( void );

    /** Forgets the instance without touching it (the compositor was removed from the chain) */
    void Release( void );

    /** The part of a colour with the luminance that the prefilter keeps: saturate( ( luminance - threshold ) x 0.5 ), 1 for a threshold of -1 or less */
    static Float32 GetPrefilterAmount( Float32 luminance, Float32 threshold );

    /** The luminance of the prefilter: 0.3 r + 0.59 g + 0.11 b */
    static Float32 GetLuminance( Float32 r, Float32 g, Float32 b );

    /** Sets the texture units of the samplers, for the shader languages that have no binding of a sampler in the source */
    virtual void notifyMaterialSetup( Ogre::uint32 passId, Ogre::MaterialPtr& material ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void notifyMaterialRender( Ogre::uint32 passId, Ogre::MaterialPtr& material ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CSceneLookBloom( const CSceneLookBloom& src );
    CSceneLookBloom& operator=( const CSceneLookBloom& src );

    Ogre::CompositorInstance* m_instance;
    const MATERIAL::CLookSettings* m_settings;
    bool m_isKernelWarned;
    Float32 m_exposure;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENELOOKBLOOM_H ? */
