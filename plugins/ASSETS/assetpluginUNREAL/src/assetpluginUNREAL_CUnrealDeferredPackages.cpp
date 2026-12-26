/*
 *  assetpluginUNREAL: the packages of the archive of a character that the character takes in through references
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALDEFERREDPACKAGES_H
#include "assetpluginUNREAL_CUnrealDeferredPackages.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALDEFERREDPACKAGES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALDEFERREDPACKAGES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealDeferredPackages::CUnrealDeferredPackages( void )
    : m_packages()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnrealDeferredPackages::IsReferenceDriven( const CORE::CString& className )
{GUCEF_TRACE;

    return "Texture2D" == className || "StaticMesh" == className || "Material" == className || "MaterialInstanceConstant" == className || "MaterialFunction" == className ||
           "MaterialFunctionMaterialLayer" == className || "MaterialFunctionMaterialLayerBlend" == className || "PhysicsAsset" == className;
}

/*-------------------------------------------------------------------------*/

void
CUnrealDeferredPackages::Add( const CORE::CString& className, const CORE::CString& objectName, const CORE::CString& packageFile, const CORE::CString& unreadableNote )
{GUCEF_TRACE;

    SPackage package;
    package.className = className;
    package.objectName = objectName;
    package.packageFile = packageFile;
    package.unreadableNote = unreadableNote;
    m_packages.push_back( package );
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealDeferredPackages::GetCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_packages.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealDeferredPackages::Report( const ASSETCONVERTER::CAssetScene& scene, const CORE::CString& subject, ASSETCONVERTER::CConversionReport& report ) const
{GUCEF_TRACE;

    CORE::CString::StringSet referenced;
    for ( size_t r=0; r<scene.m_references.size(); ++r )
        if ( !scene.m_references[ r ].target.IsNULLOrEmpty() )
            referenced.insert( scene.m_references[ r ].target );
    GUCEF::map< CORE::CString, UInt32 > used;
    UInt32 usedCount = 0;
    for ( size_t p=0; p<m_packages.size(); ++p )
    {
        const SPackage& package = m_packages[ p ];
        if ( referenced.find( package.packageFile ) != referenced.end() )
        {
            ++used[ package.className ];
            ++usedCount;
        }
        else if ( !package.unreadableNote.IsNULLOrEmpty() )
            report.AddSkipped( "unreal", package.objectName, "Class " + package.className + ": " + package.unreadableNote );
        else
            report.AddSkipped( "unreal", package.objectName, "Class " + package.className + ": nothing that is converted of the character refers to this asset, it is not part of what the character is made of" );
    }
    for ( GUCEF::map< CORE::CString, UInt32 >::const_iterator u=used.begin(); u!=used.end(); ++u )
        report.AddInfo( "unreal", subject, CORE::UInt32ToString( (*u).second ) + " packages of class " + (*u).first + " are converted where the character uses them" );
    return usedCount;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
