/*
 *  assetcookerOGRENEXT: Asset converter plugin: the cooker for OgreNext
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

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CSKELETONCOOKER_H
#define GUCEF_ASSETCOOKER_OGRENEXT_CSKELETONCOOKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_OGREV1NAMES_H
#include "pluginglueOGRECOMMON_OgreV1Names.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_OGREV1NAMES_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_OGREV1NAMES_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H
#include "assetcookerOGRENEXT_macros.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Builds the skeleton of a skin of the intermediate (OGRECOMMON::CSkeletonPlan gives its bones and clips) with the v1 skeleton
 *  classes of OgreNext and writes it as .skeleton: OgreNext reads v1 skeleton files and makes its SkeletonDef from them.
 *  The bytes are those that the cooker of Ogre 1.x writes for the same skin: the serializers of both lines write one format.
 *
 *  Needs a prepared COgreNextCookEnvironment. The work on the managers of OgreNext is done under the line lock.
 */
class GUCEF_ASSETCOOKER_OGRENEXT_EXPORT_CPP CSkeletonCooker
{
    public:

    CSkeletonCooker( const ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report );

    ~CSkeletonCooker();

    /** The key tolerance of the plan, before Build(): 0, the default, keeps every key (OGRECOMMON::CSkeletonPlan::SetKeyTolerance()) */
    void SetKeyTolerance( Float32 tolerance );

    /** Builds the skeleton of the skin under the resource name, in the resource group of the cooker */
    bool Build( UInt32 skinIndex, const CORE::CString& resourceName );

    /** Null when there is none */
    const PLUGINGLUE::OGRENEXTCOMMON::TOgreV1SkeletonPtr& GetSkeleton( void ) const;

    bool Save( const CORE::CString& vfsPath ) const;

    /** Takes the skeleton out of the skeleton manager */
    void Destroy( void );

    /** Leaves the skeleton in the skeleton manager: Destroy() and the destructor do not take it out */
    void Keep( void );

    /**
     *  Takes the SkeletonDef with the name of the skeleton out of the cache of OgreNext, which knows definitions by name only: a
     *  definition of another skeleton of that name would be used for it. Who holds the definition keeps it.
     */
    static void ForgetDefinition( const PLUGINGLUE::OGRENEXTCOMMON::TOgreV1SkeletonPtr& skeleton );

    private:

    CSkeletonCooker( const CSkeletonCooker& src );              /**< not implemented */
    CSkeletonCooker& operator=( const CSkeletonCooker& src );   /**< not implemented */

    private:

    const ASSETCONVERTER::CAssetScene& m_scene;
    ASSETCONVERTER::CConversionReport& m_report;
    PLUGINGLUE::OGRENEXTCOMMON::TOgreV1SkeletonPtr m_skeleton;
    Float32 m_keyTolerance;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CSKELETONCOOKER_H ? */
