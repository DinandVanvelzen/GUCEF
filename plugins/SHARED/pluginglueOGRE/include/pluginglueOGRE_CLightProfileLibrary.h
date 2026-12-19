/*
 *  pluginglueOGRE: the light profiles (".gupies") of the scene in one float atlas texture for the lighting state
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILELIBRARY_H
#define GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILELIBRARY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreTexture.h"

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MATERIAL_CLIGHTPROFILE_H
#include "gucefMATERIAL_CLightProfile.h"
#define GUCEF_MATERIAL_CLIGHTPROFILE_H
#endif /* GUCEF_MATERIAL_CLIGHTPROFILE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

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
 *  Keeps the light profiles by resource name ("<name>.gupies.<codec>": the codec of the data store codec registry is the
 *  last extension of the name, never assumed) and lays them out in one atlas texture of 32 bit floats
 *  (GetAtlasTextureName()) that the lighting state GucefPbrLighting samples:
 *  - a profile has N vertical samples at the angles 180 i / (N - 1) degrees, i = 0 .. N - 1, with N = 180 / (the smallest
 *    step between its vertical angles) + 1 (at least 2, at most MaxSamples): a profile whose angles lie on that grid (every
 *    evenly spaced profile) is held exactly;
 *  - a profile that is the same all around takes one row; any other takes R + 1 rows at the horizontal angles 360 j / R,
 *    j = 0 .. R, with R = 360 / (the smallest step between its horizontal angles, the step from the last to the first one
 *    around the circle included) (at least 2, at most MaxSamples); the row of 360 degrees closes the circle;
 *  - the lighting state interpolates linearly between the samples (as Sample() does on the CPU), so the profile drawn is
 *    the piecewise linear profile of MATERIAL::CLightProfile::Evaluate() wherever its angles lie on the grid.
 *  The shader parameters of a profile are (first row, R or 0 when it is the same all around, N, 1); (0, 0, 0, 0) is no
 *  profile. When the library goes from no profile to some (or back) the programs of the shader generator scheme are
 *  invalidated: the lighting state samples the atlas only while there are profiles. Owned by COgreGlobal; thread safe.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CLightProfileLibrary
{
    public:

    /** The largest number of samples of a profile along one angle */
    static const UInt32 MaxSamples = 8192;

    /** The name of the atlas texture in the internal resource group */
    static const Ogre::String& GetAtlasTextureName( void );

    CLightProfileLibrary( void );

    ~CLightProfileLibrary();

    /**
     *  Loads a profile from the Ogre resource groups (the empty group: every group) unless it is loaded; false with a
     *  problem when it cannot be read or is refused (logged once)
     */
    bool Load( const CORE::CString& resourceName, CORE::CString& problem, const CORE::CString& group = CORE::CString() );

    /** Adds a profile under a name, or replaces it; false with a problem when the profile is not valid */
    bool Add( const CORE::CString& resourceName, const MATERIAL::CLightProfile& profile, CORE::CString& problem );

    bool IsLoaded( const CORE::CString& resourceName ) const;

    /** Whether the library holds at least one profile */
    bool HasProfiles( void ) const;

    /** The profile of a name; false when it is not loaded */
    bool GetProfile( const CORE::CString& resourceName, MATERIAL::CLightProfile& profile ) const;

    /** The shader parameters of a profile: (first row, R or 0, N, 1); false and (0, 0, 0, 0) when it is not loaded */
    bool GetShaderParameters( const CORE::CString& resourceName, Float32 parameters[ 4 ] ) const;

    /** The relative intensity of a profile at the angles in degrees as the lighting state takes it from the atlas */
    Float32 Sample( const CORE::CString& resourceName, Float32 vertical, Float32 horizontal ) const;

    /** The width and height of the atlas in texels */
    void GetAtlasSize( UInt32& width, UInt32& height ) const;

    /**
     *  The atlas texture with the current profiles, made when there is a render system and it does not exist yet; NULL
     *  without a render system. The texture manager owns it (the library finds it by name): it goes with the Root.
     */
    Ogre::TexturePtr GetAtlasTexture( void );

    void Remove( const CORE::CString& resourceName );

    /** Removes every profile and the atlas texture */
    void Clear( void );

    private:

    CLightProfileLibrary( const CLightProfileLibrary& src );              /**< not implemented */
    CLightProfileLibrary& operator=( const CLightProfileLibrary& src );   /**< not implemented */

    /** A profile and its place in the atlas */
    class CEntry
    {
        public:

        CEntry( void );

        MATERIAL::CLightProfile profile;
        UInt32 firstRow;
        UInt32 columns;     /**< R; 0 when the profile is the same all around */
        UInt32 samples;     /**< N */
    };

    typedef GUCEF::map< CORE::CString, CEntry > TEntryMap;

    void Rebuild( bool hadProfiles );
    Ogre::TexturePtr FindTexture( void ) const;
    void UpdateTexture( Ogre::Texture& texture );
    Float32 GetTexel( UInt32 x, UInt32 y ) const;

    TEntryMap m_entries;
    CORE::CString::StringSet m_refused;
    MATERIAL::CLightProfile::TFloatVector m_atlas;
    UInt32 m_width;
    UInt32 m_height;
    MT::CMutex m_lock;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILELIBRARY_H ? */
