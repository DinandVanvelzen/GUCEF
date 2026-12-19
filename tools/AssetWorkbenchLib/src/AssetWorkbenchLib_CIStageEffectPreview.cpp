/*
 *  AssetWorkbenchLib: the effect preview of the workbench behind an interface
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
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSPECIALEFFECTDEFINITION_H
#include "pluginglueOGRE_CSpecialEffectDefinition.h"
#define GUCEF_PLUGINGLUE_OGRE_CSPECIALEFFECTDEFINITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSPECIALEFFECTDEFINITION_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETMOUNTER_H
#include "AssetWorkbenchLib_CAssetMounter.h"
#define ASSETWORKBENCHLIB_CASSETMOUNTER_H
#endif /* ASSETWORKBENCHLIB_CASSETMOUNTER_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include <algorithm>

#include "AssetWorkbenchLib_CIStageEffectPreview.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef PLUGINGLUE::OGRE::CEffectDefinition TDefinition;
typedef PLUGINGLUE::OGRE::CSpecialEffectDefinition TSpecialDefinition;

bool
IsEffectFile( const CORE::CString& path )
{
    return CIStageEffectPreview::EFFECTKIND_ANY != CIStageEffectPreview::KindOfFile( path );
}

}

const char* const CIStageEffectPreview::ClipName = "effect";

/*-------------------------------------------------------------------------*/

CIStageEffectPreview::CIStageEffectPreview( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIStageEffectPreview::~CIStageEffectPreview()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIStageEffectPreview::EEffectKind
CIStageEffectPreview::KindOfFile( const CORE::CString& path )
{GUCEF_TRACE;

    const CORE::CString extension = ASSETCONVERTER::CVfsPaths::ExtensionOf( path ).Lowercase();
    if ( extension == TDefinition::FileExtension )
        return EFFECTKIND_VISUAL;
    if ( extension == TSpecialDefinition::FileExtension )
        return EFFECTKIND_SPECIAL;
    if ( extension == AUDIO::CAudioFxDefinition::FileExtension )
        return EFFECTKIND_AUDIO;
    return EFFECTKIND_ANY;
}

/*-------------------------------------------------------------------------*/

void
CIStageEffectPreview::FindEffectFiles( const CAssetMounter& mounter, CORE::CString::StringVector& vfsPaths, UInt32 maxFiles )
{GUCEF_TRACE;

    vfsPaths.clear();
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CString::StringSet seen;
    const char* const extensions[] = { TDefinition::FileExtension, TSpecialDefinition::FileExtension, AUDIO::CAudioFxDefinition::FileExtension };
    for ( UInt32 m=0; m<mounter.GetMountCount() && (UInt32) vfsPaths.size() < maxFiles; ++m )
    {
        const CAssetMounter::SMount& mount = mounter.GetMount( m );
        for ( size_t e=0; e<sizeof( extensions ) / sizeof( extensions[ 0 ] ); ++e )
        {
            CORE::CString::StringVector files;
            vfs.GetFileList( files, mount.mountPoint, true, true, CORE::CString( "*." ) + extensions[ e ], maxFiles );
            for ( size_t f=0; f<files.size() && (UInt32) vfsPaths.size() < maxFiles; ++f )
            {
                const CORE::CString path = CAssetMounter::NormalizePath( files[ f ] );
                if ( IsEffectFile( path ) && seen.insert( path ).second )
                    vfsPaths.push_back( path );
            }
        }
    }
    std::sort( vfsPaths.begin(), vfsPaths.end() );
}


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
