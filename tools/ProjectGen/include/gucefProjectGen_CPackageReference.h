/*
 *  ProjectGen: GUCEF module providing the business logic to generate module/project files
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

#ifndef GUCEF_PROJECTGEN_CPACKAGEREFERENCE_H
#define GUCEF_PROJECTGEN_CPACKAGEREFERENCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_PROJECTGEN_MACROS_H
#include "gucefProjectGen_macros.h"
#define GUCEF_PROJECTGEN_MACROS_H
#endif /* GUCEF_PROJECTGEN_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Says that a BinaryPackage module is the package of a package feed, the contents of the <Package> element
 *  of a ModuleInfo.xml:
 *
 *    <Module Name="GameActivity" Type="BinaryPackage" Platform="android">
 *      <Package Feed="google-maven" ExternalPackageName="androidx.games:games-activity" Version="4.4.2"
 *               Prefab="game-activity" />
 *    </Module>
 *
 *  The name of the module is the alias that modules depend on. Feed is the name of a feed in PackageFeeds.xml,
 *  ExternalPackageName the name of the package in the context of that feed and Version the exact version.
 *  Every other attribute is an option for the provider of the feed type.
 *  The package files are fetched into the dir of the feed below the packages dir the module is defined in.
 */
class GUCEF_PROJECTGEN_PUBLIC_CPP CPackageReference : public CORE::CIDataNodeSerializable
{
    public:

    static const CORE::CString ClassTypeName;

    CORE::CString feedName;                 // name of the feed in PackageFeeds.xml
    CORE::CString externalPackageName;      // name of the package in the context of the feed
    CORE::CString version;                  // exact version of the package
    CORE::CStringMap options;               // attributes for the provider of the feed type

    CPackageReference( void );

    CPackageReference( const CPackageReference& src );

    virtual ~CPackageReference() GUCEF_VIRTUAL_OVERRIDE;

    CPackageReference& operator=( const CPackageReference& src );

    /**
     *  True when the reference names a feed and a package
     */
    bool IsSet( void ) const;

    void Clear( void );

    /**
     *  A reference that is set stays as it is, unless onConflictOriginalInfoStays is false
     */
    bool Merge( const CPackageReference& referenceToMergeIn ,
                bool onConflictOriginalInfoStays = true     );

    /**
     *  Writes a <Package> child under the given node, if the reference is set
     */
    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Reads the <Package> child of the given node, if there is one
     */
    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PROJECTGEN_CPACKAGEREFERENCE_H ? */
