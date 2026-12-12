/*
 *  assetpluginUNREAL: Reads the actors of a World export into a CUnrealLevel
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVEL_H
#include "assetpluginUNREAL_CUnrealLevel.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVEL_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVEL_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads a World export: the level, its actors with their components, the streaming levels, and the external actor packages of a level
 *  that the editor stores one package per actor. The external packages are opened here and owned by the reader: GetPackages() holds
 *  the level package (the one passed to Read, not owned) and then the external packages in the order of CUnrealLevel::externalPackages.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealLevelReader
{
    public:

    CUnrealLevelReader( void );
    ~CUnrealLevelReader();

    bool Read( CUnrealPackage& worldPackage, UInt32 worldExport, const CUnrealObjectPathResolver& resolver, CUnrealLevel& out );

    /** [ level package, external packages... ] */
    const GUCEF::vector< CUnrealPackage* >& GetPackages( void ) const;

    const CORE::CString& GetError( void ) const;

    const CORE::CString::StringVector& GetNotes( void ) const;

    private:
    CUnrealLevelReader( const CUnrealLevelReader& src );
    CUnrealLevelReader& operator=( const CUnrealLevelReader& src );

    void ClearExternalPackages( void );

    private:
    GUCEF::vector< CUnrealPackage* > m_packages;
    UInt32 m_ownedFrom;                         /**< the packages from this index on are owned */
    CORE::CString m_error;
    CORE::CString::StringVector m_notes;
};

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELREADER_H ? */
