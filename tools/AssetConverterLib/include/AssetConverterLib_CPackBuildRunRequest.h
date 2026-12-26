/*
 *  AssetConverterLib: what a build runs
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDRUNREQUEST_H
#define ASSETCONVERTERLIB_CPACKBUILDRUNREQUEST_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDRUNOPTIONS_H
#include "AssetConverterLib_CPackBuildRunOptions.h"
#define ASSETCONVERTERLIB_CPACKBUILDRUNOPTIONS_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDRUNOPTIONS_H ? */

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

class CIPackBuildKeySource;
class CIPackBuildObserver;
class CIPackBuildSourceResolver;
class CPackBuildCache;
class CPackBuildPlan;
class CPackProject;
class CPlatformProfileRegistry;

/*-------------------------------------------------------------------------*/

/** what a build runs */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildRunRequest
{
    public:

    CPackBuildRunRequest( void );

    /** Not owned, a snapshot that nobody changes during the run */
    const CPackProject* GetProject( void ) const { return m_project; }
    void SetProject( const CPackProject* value ) { m_project = value; }

    /** Not owned */
    const CPackBuildPlan* GetPlan( void ) const { return m_plan; }
    void SetPlan( const CPackBuildPlan* value ) { m_plan = value; }

    /** Not owned */
    const CPlatformProfileRegistry* GetProfiles( void ) const { return m_profiles; }
    void SetProfiles( const CPlatformProfileRegistry* value ) { m_profiles = value; }

    /** Not owned */
    CIPackBuildSourceResolver* GetResolver( void ) const { return m_resolver; }
    void SetResolver( CIPackBuildSourceResolver* value ) { m_resolver = value; }

    /** Not owned */
    CPackBuildCache* GetCache( void ) const { return m_cache; }
    void SetCache( CPackBuildCache* value ) { m_cache = value; }

    /** Not owned */
    CIPackBuildKeySource* GetKeySource( void ) const { return m_keySource; }
    void SetKeySource( CIPackBuildKeySource* value ) { m_keySource = value; }

    /** Not owned, may be NULL */
    CIPackBuildObserver* GetObserver( void ) const { return m_observer; }
    void SetObserver( CIPackBuildObserver* value ) { m_observer = value; }

    const CPackBuildRunOptions& GetOptions( void ) const { return m_options; }
    CPackBuildRunOptions& GetOptions( void ) { return m_options; }
    void SetOptions( const CPackBuildRunOptions& value ) { m_options = value; }

    private:

    const CPackProject* m_project;
    const CPackBuildPlan* m_plan;
    const CPlatformProfileRegistry* m_profiles;
    CIPackBuildSourceResolver* m_resolver;
    CPackBuildCache* m_cache;
    CIPackBuildKeySource* m_keySource;
    CIPackBuildObserver* m_observer;
    CPackBuildRunOptions m_options;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDRUNREQUEST_H ? */
