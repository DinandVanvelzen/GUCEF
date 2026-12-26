/*
 *  AssetConverterLib: cooks an intermediate for an engine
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDCOOKSTEPEXECUTOR_H
#define ASSETCONVERTERLIB_CPACKBUILDCOOKSTEPEXECUTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDSTEPEXECUTOR_H
#include "AssetConverterLib_CIPackBuildStepExecutor.h"
#define ASSETCONVERTERLIB_CIPACKBUILDSTEPEXECUTOR_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDSTEPEXECUTOR_H ? */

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

class CCookProfile;
class CPackBuildSource;
class CPackBuildStepContext;
class CPackBuildStepResult;

/*-------------------------------------------------------------------------*/

/**
 *  Cooks an intermediate with the cooker of the engine of the variant (CIAssetCooker). The cookers are not thread safe in
 *  a process, so the steps run one at a time, under CCookPhaseLock.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildCookStepExecutor : public CIPackBuildStepExecutor
{
    public:

    CPackBuildCookStepExecutor( void );

    virtual ~CPackBuildCookStepExecutor() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetOperation( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetVersion( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsBlocked( const CPackBuildStepContext& context, CORE::CString& reason ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetPluginVersions( const CPackBuildStepContext& context, CORE::CDataNode& versions ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool RunsAlone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Execute( const CPackBuildStepContext& context, CPackBuildStepResult& result ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  The cooked files that a store has of an asset for an engine: 'result' has them relative to 'vfsFolder' under the names
     *  they are loaded by, the one with 'packPath' as the main file. False with the reason when they cannot stand for a cook
     *  with the profile: another engine, stale, other settings, another version of the cooker or another path
     */
    static bool FindInStore( const CPackBuildSource& source, const CORE::CString& engine, const CCookProfile& profile, const CORE::CString& packPath,
                             CORE::CString& vfsFolder, CPackBuildStepResult& result, CORE::CString& reason );

    /**
     *  The resource path that a cook for a place in a pack uses. The cooked files of an asset lie in a folder with its name, so a
     *  place in such a folder gives the folder above it, and the files name each other as those of a store do. The same goes for a
     *  place in a folder with the name of the file itself (MakeOutputPath())
     */
    static CORE::CString MakeResourcePath( const CORE::CString& packPath, const CORE::CString& assetPath );

    /**
     *  What the files of the asset are named after for a place in a pack: "large" for "rocks/large/large.mesh", so that the materials
     *  are "rocks/large/large.material.json" and nothing in the pack tells where the source was. Empty, for the path of the asset, for
     *  a place in a folder with another name than the file and for the place that a cook of the store has
     */
    static CORE::CString MakeOutputPath( const CORE::CString& packPath, const CORE::CString& assetPath );

    /**
     *  The files of the result that the main file needs: those it names, directly and through others, and those that no other
     *  file of the asset names, unless they are a mesh or scene of their own. Sorted, without the main file
     */
    static void GetCompanions( const CPackBuildStepResult& result, CORE::CString::StringVector& files );

    private:

    CPackBuildCookStepExecutor( const CPackBuildCookStepExecutor& src );              /**< not implemented */
    CPackBuildCookStepExecutor& operator=( const CPackBuildCookStepExecutor& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDCOOKSTEPEXECUTOR_H ? */
