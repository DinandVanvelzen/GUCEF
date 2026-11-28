/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_PRODMAN_CLAUNCHDESCRIPTOR_H
#define GUCEF_PRODMAN_CLAUNCHDESCRIPTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_PRODMAN_MACROS_H
#include "gucefPRODMAN_macros.h"
#define GUCEF_PRODMAN_MACROS_H
#endif /* GUCEF_PRODMAN_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  How a product is started (gucefPRODMAN design section 6): the launch plan of a target. The executable and the working
 *  directory are paths relative to the content root of the install, the directory the active release is in (for the
 *  side by side layout the 'current' directory of the install root), so a plan names the same file for every release. The
 *  arguments are handed to the product as they are, one each; the environment holds the variables that are set (or
 *  replaced) in the environment of the product on top of the environment of the launcher.
 *
 *  waitForExit makes the launch last as long as the product runs and report its exit code; without it the launch ends once
 *  the product is started. exitTimeoutMs bounds that wait (0: no limit; the product is ended when it is over). detach
 *  starts the product in a session of its own, so that it outlives the process that launched it and gets none of its terminal
 *  signals, its standard streams and the descriptors it holds are not the product's; it is the default. A product that is
 *  not detached ends with the object that launched it.
 *
 *  A plan may differ per platform: the entries of "platforms" are keyed by CORE::GetPlatformName() ("linux", "windows",
 *  "macos", ...) or by that name, a dash and CORE::GetArchitectureName() ("linux-arm64"). Resolve() applies, in this order,
 *  the entry of the platform and the entry of the platform with the architecture on top of the plan itself: an entry
 *  replaces the executable, the working directory, the arguments (a list that is given, even when it is empty), waitForExit
 *  and detach where it gives them, and adds to the environment. A plan whose own executable is empty is valid when the
 *  entries give one for the platforms it is for; it cannot be resolved on another platform.
 *
 *  The configuration form (Serialize(), Deserialize()):
 *
 *    { "executable": "bin/app", "arguments": [ "--serve" ], "workingDirectory": "bin", "environment": { "MODE": "prod" },
 *      "waitForExit": false, "detach": true, "exitTimeoutMs": 0,
 *      "platforms": { "windows": { "executable": "bin/app.exe" }, "linux-arm64": { "arguments": [ "--arm" ] } } }
 *
 *  Plain data, no locks.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CLaunchDescriptor : public CORE::CIDataNodeSerializable
{
    public:

    static const UInt32 CurrentVersion = 1;
    static const UInt32 MaxArguments = 256;
    static const UInt32 MaxEnvironmentEntries = 256;
    static const UInt32 MaxOverrides = 64;
    static const UInt32 MaxPathBytes = 1024;
    static const UInt32 MaxArgumentBytes = 32768;
    static const UInt32 MaxExitTimeoutMs = 86400000;    /**< one day */

    /** What a platform entry changes of the plan; what is not given is not changed */
    struct GUCEF_PRODMAN_PUBLIC_CPP SOverride
    {
        CORE::CString executable;                       /**< empty: not changed */
        bool hasArguments;
        CORE::CString::StringVector arguments;          /**< replaces the arguments when hasArguments */
        CORE::CString workingDirectory;                 /**< empty: not changed */
        CORE::CString::StringMap environment;           /**< set on top of the environment of the plan */
        bool hasWaitForExit;
        bool waitForExit;
        bool hasDetach;
        bool detach;

        SOverride( void );

        bool operator==( const SOverride& other ) const;
    };
    typedef GUCEF::map< CORE::CString, SOverride > TOverrideMap;

    /** What is started on one platform: the plan with the entries of the platform applied; paths still relative to the content root */
    struct GUCEF_PRODMAN_PUBLIC_CPP SPlan
    {
        CORE::CString executable;
        CORE::CString::StringVector arguments;
        CORE::CString workingDirectory;
        CORE::CString::StringMap environment;
        bool waitForExit;
        bool detach;
        UInt32 exitTimeoutMs;

        SPlan( void );
    };

    CORE::CString executable;                           /**< relative to the content root of the install; empty for none (see the class description) */
    CORE::CString::StringVector arguments;
    CORE::CString workingDirectory;                     /**< relative to the content root; empty: the content root itself */
    CORE::CString::StringMap environment;
    bool waitForExit;                                   /**< default false */
    bool detach;                                        /**< default true */
    UInt32 exitTimeoutMs;                               /**< the longest wait for the exit; 0 for no limit */
    TOverrideMap platforms;                             /**< "platform" or "platform-architecture" to what it changes */

    CLaunchDescriptor( void );

    CLaunchDescriptor( const CLaunchDescriptor& src );

    virtual ~CLaunchDescriptor();

    CLaunchDescriptor& operator=( const CLaunchDescriptor& src );

    bool operator==( const CLaunchDescriptor& other ) const;

    bool operator!=( const CLaunchDescriptor& other ) const;

    /** Whether the target has no launch plan: no executable of its own and none in any platform entry */
    bool IsEmpty( void ) const;

    /**
     *  Whether the plan can be used: paths that stay below the content root (relative, no drive, no "..") and are not
     *  longer than MaxPathBytes, bounded arguments, environment names that are names (not empty, no '=' or control
     *  characters), an exit timeout of at most a day, platform keys of the form "platform" or "platform-architecture" in
     *  lower case, and an executable somewhere unless the plan is the default one (no plan at all). The entries are checked as the plan is.
     *
     *  @param reason receives why not, empty when valid
     */
    bool IsValid( CORE::CString& reason ) const;

    /**
     *  The plan for a platform: this plan with the entry of the platform and then the entry of the platform with the
     *  architecture applied. False with the reason when the result has no executable.
     */
    bool Resolve( const CORE::CString& platform, const CORE::CString& architecture, SPlan& plan, CORE::CString& error ) const;

    /** The plan for the platform and architecture this code runs on (CORE::GetPlatformName(), CORE::GetArchitectureName()) */
    bool Resolve( SPlan& plan, CORE::CString& error ) const;

    /**
     *  Whether the path stays below the directory it is relative to: not empty, no leading separator, no drive letter,
     *  no ".." element (either kind of separator), no control characters, at most MaxPathBytes bytes
     */
    static bool IsRelativePathBelowRoot( const CORE::CString& path );

    /** "platform" or "platform-architecture" in lower case letters, digits and underscores */
    static bool IsValidPlatformKey( const CORE::CString& key );

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    /** False when the document is of an unknown version, or an entry cannot be read; what is not given keeps its default */
    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    static bool IsValidEntry( const CORE::CString& executable, const CORE::CString& workingDirectory, const CORE::CString::StringVector* arguments,
                              const CORE::CString::StringMap& environment, const CORE::CString& where, CORE::CString& reason );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CLAUNCHDESCRIPTOR_H ? */
