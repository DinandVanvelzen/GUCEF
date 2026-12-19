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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLIGHTPROFILES_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLIGHTPROFILES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MATERIAL_CLIGHTPROFILE_H
#include "gucefMATERIAL_CLightProfile.h"
#define GUCEF_MATERIAL_CLIGHTPROFILE_H
#endif /* GUCEF_MATERIAL_CLIGHTPROFILE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H
#include "pluginglueOGRENEXT_COgreNextHlmsPassFeature.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

#include "OgrePrerequisites.h"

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

class COgreNextHlmsPbs;

/**
 *  The light profiles of spot and point lights (MATERIAL::CLightProfile, the files .gupies) and the mask channels of these lights in the baked lighting
 *  (COgreNextBakedLighting), for the PBS of GUCEF.
 *
 *  The profiles are rows of the texture that the PBS of OgreNext has for them: the relative intensity by the angle from the axis of the light, 0 to 180
 *  degrees. A profile that depends on the angle about the axis too has a row per horizontal angle and the first one again; the horizontal angle 0 is
 *  the local +X axis of the light and 90 degrees its local +Y axis. The first row is 1.
 *
 *  A light with a profile or a mask channel has a record, whose number OgreNext gives the shaders as the index of its light profile. The records are in the
 *  pass buffer, so a light that turns takes its profile along.
 *
 *  The HLMS has one (COgreNextHlmsPbs::GetLightProfiles()). A light has to stay until its profile and its mask channel are taken away again.
 *  Use from the thread that renders
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextLightProfiles : public COgreNextHlmsPassFeature
{
    public:

    static const Int32 Order = 550;

    /** The number of angles of a row: the profile is linear between them */
    static const UInt32 SampleCount = 1024;

    /** The number of lights that can have a record */
    static const UInt32 MaxLights = 64;

    explicit COgreNextLightProfiles( COgreNextHlmsPbs& hlms );

    virtual ~COgreNextLightProfiles();

    /** Takes the profiles and the records of the lights away. The render system has to be there still */
    void Clear( void );

    /** Adds a profile or replaces the one of that name. False with the reason */
    bool Add( const CORE::CString& name, const MATERIAL::CLightProfile& profile, CORE::CString& problem );

    /** Reads "<name>.gupies.<codec>" from a resource group with the data store codec of its last extension and adds it by its name. An
     *  empty group searches all */
    bool Load( const CORE::CString& name, const CORE::CString& resourceGroup, CORE::CString& problem );

    bool Has( const CORE::CString& name ) const;

    /** Gives a light a profile, the empty name takes it away. False when there is no such profile, the light is neither a spot nor a point light, or
     *  MaxLights others have a record */
    bool Assign( Ogre::Light& light, const CORE::CString& name );

    /** The channel 0 to 3 of the baked masks that shades a spot or point light, -1 for none. False as Assign() */
    bool SetMaskChannel( Ogre::Light& light, Int32 channel );

    UInt32 GetLightCount( void ) const;

    virtual void SetPassProperties( Ogre::Hlms& hlms, const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetPassDataSize( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void WritePassData( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager, Float32* data ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    class CProfile
    {
        public:

        CProfile( void );

        CORE::CString name;
        UInt32 columns;                             /**< the steps about the axis, 0 for a profile that is the same all around */
        MATERIAL::CLightProfile::TFloatVector rows;
    };
    typedef GUCEF::vector< CProfile > TProfileVector;

    /** A light; the place in the list is its light profile index less 1 */
    class CRecord
    {
        public:

        CRecord( void );

        Ogre::Light* light;                         /**< NULL for a free place */
        Int32 profile;                              /**< -1 for none */
        Int32 channel;                              /**< -1 for none */
    };
    typedef GUCEF::vector< CRecord > TRecordVector;

    Int32 FindProfile( const CORE::CString& name ) const;

    /** The record of a light, a new one when it has none. NULL when there is no place */
    CRecord* GetRecord( Ogre::Light& light );

    /** Frees a record that has nothing */
    void Tidy( CRecord& record );

    /** The number of records in the pass buffer: each number makes other shaders */
    UInt32 GetCapacity( void ) const;

    void Upload( void );

    void DestroyTexture( void );

    COgreNextLightProfiles( const COgreNextLightProfiles& src );              /**< not implemented */
    COgreNextLightProfiles& operator=( const COgreNextLightProfiles& src );   /**< not implemented */

    private:

    COgreNextHlmsPbs* m_hlms;
    Ogre::TextureGpu* m_texture;
    TProfileVector m_profiles;
    TRecordVector m_records;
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLIGHTPROFILES_H ? */
