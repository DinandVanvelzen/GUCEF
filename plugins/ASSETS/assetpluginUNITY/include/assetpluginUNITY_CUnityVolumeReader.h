/*
 *  reads the Volume components of a Unity scene and the volume profiles they use into the look of the scene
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYVOLUMEREADER_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYVOLUMEREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#include "assetpluginUNITY_macros.h"
#define GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_MACROS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#include "assetpluginUNITY_CUnityProject.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYPROJECT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYVOLUMEENVIRONMENTCONVERTER_H
#include "assetpluginUNITY_CUnityVolumeEnvironmentConverter.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYVOLUMEENVIRONMENTCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYVOLUMEENVIRONMENTCONVERTER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETLOOKVOLUME_H
#include "AssetConverterLib_CAssetLookVolume.h"
#define ASSETCONVERTERLIB_CASSETLOOKVOLUME_H
#endif /* ASSETCONVERTERLIB_CASSETLOOKVOLUME_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads the Volume components (the MonoBehaviour of the Volume script of the render pipelines package, or of the
 *  PostProcessVolume script of Post Processing v2) with the volume profiles they use:
 *   - a global volume applies everywhere: its profile is converted and applied to the environment of the scene, in the
 *     order of priority (the higher priority replaces the groups of the lower one: the exposure, grading, tonemapping, bloom,
 *     vignette and indirect lighting groups of the look, the fog, sky and clouds of the environment). A weight of 0 turns the
 *     volume off. A weight below 1 blends the volume with those below it: its groups of the look become a look volume
 *     of an extent so large that it holds the camera wherever it is (with the weight as its weight, so that the runtime blends it
 *     the way Unity does), and so do the global volumes of a higher priority, to keep the order; its fog, sky and clouds
 *     are applied in full and reported.
 *   - the render pipeline HDRP has a default volume profile that applies below every volume (the HDRP Global Settings asset,
 *     'm_DefaultVolumeProfile'): it is converted first when the scene is a scene of HDRP; without an exposure override of any
 *     volume the exposure is fixed at EV100 0, the default of HDRP.
 *   - a local volume becomes a CAssetLookVolume of the scene: the first Box or Sphere collider of its GameObject is the shape
 *     (the extents are scaled by the lossy scale of the node; a collider with a centre gets a child node at the centre),
 *     blendDistance, priority and weight as they are, the falloff of the package: the quadratic one of the render
 *     pipelines (1 - d^2 / blend^2) or the halved distance one of Post Processing v2. The fog, sky and cloud overrides of a
 *     local volume have no counterpart in the look volume and are reported; the further colliders of the volume are reported.
 *  The members read are m_IsGlobal (isGlobal), priority, blendDistance, weight, sharedProfile (m_SharedProfile,
 *  m_InternalProfile, profile) and m_Enabled; the profile is a VolumeProfile asset whose 'components' list (the 'settings'
 *  list of a PostProcessProfile) refers to the MonoBehaviour documents of the components in the same file. m_IsGlobal,
 *  priority, blendDistance, weight and sharedProfile of the Volume and m_DefaultVolumeProfile of the HDRP Global Settings
 *  were measured on HDRP packages; the other member names are those of the packages as documented.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityVolumeReader
{
    public:

    static const CORE::CString VolumeScriptGuid;                /**< "172515602e62fb746b5d573b38a5fe58": the Volume script of the render pipelines package */
    static const CORE::CString PostProcessVolumeScriptGuid;     /**< "8b9a305e18de0c04dbd257a21cd47087": the PostProcessVolume script of Post Processing v2 */
    static const Int32 MonoBehaviourClassId;                    /**< 114 */

    /** A Volume component found in a scene: the node of its GameObject, a copy of its body and the file it is in */
    class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CVolumeSource
    {
        public:

        CVolumeSource( UInt32 node, const CORE::CDataNode& body, const CORE::CString& vfsPath );

        UInt32 GetNode( void ) const;
        const CORE::CDataNode& GetBody( void ) const;
        const CORE::CString& GetVfsPath( void ) const;

        private:

        UInt32 m_node;
        CORE::CDataNode m_body;
        CORE::CString m_vfsPath;
    };
    typedef GUCEF::vector< CVolumeSource > TVolumeSourceVector;

    explicit CUnityVolumeReader( CUnityProject& project );

    /** Whether the body of a MonoBehaviour document is a Volume component, by its script GUID or by the class in its m_EditorClassIdentifier */
    static bool IsVolume( const CORE::CDataNode& body );

    /**
     *  Converts the volumes into the environment and the look volumes of the scene of the project; the nodes of the volumes
     *  that are not active in Unity are in 'inactive' and left out. The number of volumes converted.
     */
    UInt32 ReadVolumes( const TVolumeSourceVector& volumes, const GUCEF::set< Int64 >& inactive, bool isHdrp = false );

    /**
     *  Whether the last ReadVolumes() found the scene to be a scene of HDRP: 'isHdrp' was given, or a profile holds a component
     *  that only HDRP has (the sky, visual environment, indirect lighting controller, cloud and shadow components)
     */
    bool IsHdrp( void ) const;

    private:

    typedef GUCEF::vector< std::pair< CORE::CString, CORE::CDataNode > > TProfileComponentVector;

    /** Converts the components of a profile: the look components into 'look', the environment ones are pointed at in 'environment'; what is not converted is reported */
    void ConvertComponents( const TProfileComponentVector& components, const CORE::CString& subject, const CORE::CString& profileName, ASSETCONVERTER::CAssetLookSettings& look,
                            CUnityVolumeEnvironmentConverter::TComponentVector& environment );

    /** Applies the default volume profile of HDRP (the HDRP Global Settings asset of the package) to the scene; false when the package has none */
    bool ReadDefaultProfile( void );

    /** The components of the profile of a volume, in the order of the profile; the name of the profile asset says where they came from */
    bool LoadProfile( const CORE::CDataNode& volume, const CORE::CString& ownPath, TProfileComponentVector& components, CORE::CString& profileName );

    bool ReadShape( const CVolumeSource& source, const CORE::CString& subject, ASSETCONVERTER::CAssetLookVolume& volume );

    CUnityVolumeReader( const CUnityVolumeReader& src );            /**< not implemented */
    CUnityVolumeReader& operator=( const CUnityVolumeReader& src ); /**< not implemented */

    CUnityProject& m_project;
    bool m_isHdrp;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYVOLUMEREADER_H ? */
