/*
 *  AssetConverterLib: the authored animation clips of an asset in the intermediate of a pack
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

#ifndef ASSETCONVERTERLIB_CAUTHOREDCLIPS_H
#define ASSETCONVERTERLIB_CAUTHOREDCLIPS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CANIMATIONCLIP_H
#include "gucefANIMATION_CAnimationClip.h"
#define GUCEF_ANIMATION_CANIMATIONCLIP_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIP_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CConversionReport;

/*-------------------------------------------------------------------------*/

/**
 *  The authored clips of an asset: the clips people or tools made for it (generated, retargeted, edited by hand) that lie
 *  beside its intermediate as "<asset path without its extension>.authored-clips/<name>.gucanim". They are inputs: a
 *  conversion never writes them. ("<stem>.clips" is the folder of the clips a conversion makes, CAssetAnimationExporter.)
 *
 *  A file "<name>.clip.json" beside "<name>.gucanim" overrides what the clip file says about itself: "name" (a string),
 *  "loop" (a boolean), "tags" (an array of tag paths, replacing those of the clip) and "events" (an array of objects with
 *  "time" in seconds and "name", optionally "int", "float" and "string", replacing the events of the clip).
 *
 *  AddToScene() makes each clip an animation of a scene, which is how a cooker puts it into its runtime files: skeleton
 *  space clips by the names of their bones, role space clips through the rig mapping of the asset. An authored clip takes
 *  the place of an animation of the same name: its keys of the joints go, keys of other nodes and of morph targets stay
 *  with the authored clip. The root motion of a clip that plays once is put into the root bones; a looping clip stays in
 *  place, since a runtime file has no motion apart from its bones.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAuthoredClips
{
    public:

    static const CORE::CString FolderSuffix;    /**< ".authored-clips" */
    static const CORE::CString ClipSuffix;      /**< ".gucanim" */
    static const CORE::CString MetaSuffix;      /**< ".clip.json" */
    static const UInt32 MaxClips = 512;         /**< per asset */

    /** The lowest and highest rate at which a clip is sampled into the keys of a scene */
    static const UInt32 MinimumSampleRate = 30;
    static const UInt32 MaximumSampleRate = 120;
    static const UInt32 MaximumSamples = 36000;     /**< of one clip */

    struct ASSETCONVERTERLIB_PUBLIC_CPP SClip
    {
        CORE::CString path;                     /**< the VFS path of the clip file */
        ANIMATION::TAnimationClipPtr clip;      /**< with the overrides of its ".clip.json" applied */
    };
    typedef GUCEF::vector< SClip > TClipVector;

    /** Further names under which the bones of the scene are known (those of a runtime), per name the node of the joint */
    typedef GUCEF::map< CORE::CString, UInt32 > TBoneNameMap;

    /** The folder of the authored clips of an asset below an intermediate folder */
    static CORE::CString GetFolder( const CORE::CString& intermediateDir, const CORE::CString& assetPath );

    /** The clips of a folder, sorted by file name; 'problems' gets one line per file that cannot be used */
    static void LoadFolder( const CORE::CString& vfsFolder, TClipVector& clips, CORE::CString::StringVector& problems );

    /** Reads one clip file and the ".clip.json" beside it when there is one. False with the reason */
    static bool LoadClip( const CORE::CString& vfsPath, ANIMATION::TAnimationClipPtr& clip, CORE::CString& problem );

    /** Applies the members of a ".clip.json" document to a clip */
    static void ApplyMeta( const CORE::CDataNode& meta, ANIMATION::CAnimationClip& clip );

    /**
     *  Adds the authored clips of the asset to the animations of its scene. Clips that cannot be used are warnings of
     *  the report. 'boneNames' may be NULL. Returns the number of animations added
     */
    static UInt32 AddToScene( CAssetScene& scene                    ,
                              const CORE::CString& intermediateDir  ,
                              const CORE::CString& assetPath        ,
                              const TBoneNameMap* boneNames         ,
                              CConversionReport& report             );

    private:

    CAuthoredClips( void );
    ~CAuthoredClips();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CAUTHOREDCLIPS_H ? */
