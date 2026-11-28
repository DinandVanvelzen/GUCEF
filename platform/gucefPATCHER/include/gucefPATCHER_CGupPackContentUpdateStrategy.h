/*
 *  gucefPATCHER: GUCEF module providing a release distribution and update engine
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

#ifndef GUCEF_PATCHER_CGUPPACKCONTENTUPDATESTRATEGY_H
#define GUCEF_PATCHER_CGUPPACKCONTENTUPDATESTRATEGY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PATCHER_MACROS_H
#include "gucefPATCHER_macros.h"
#define GUCEF_PATCHER_MACROS_H
#endif /* GUCEF_PATCHER_MACROS_H ? */

#ifndef GUCEF_PATCHER_ICONTENTUPDATESTRATEGY_H
#include "gucefPATCHER_IContentUpdateStrategy.h"
#define GUCEF_PATCHER_ICONTENTUPDATESTRATEGY_H
#endif /* GUCEF_PATCHER_ICONTENTUPDATESTRATEGY_H ? */

#ifndef GUCEF_PATCHER_CGUPPACKCONTENTUPDATESETTINGS_H
#include "gucefPATCHER_CGupPackContentUpdateSettings.h"
#define GUCEF_PATCHER_CGUPPACKCONTENTUPDATESETTINGS_H
#endif /* GUCEF_PATCHER_CGUPPACKCONTENTUPDATESETTINGS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFS { class CVFS; }
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The strategy of the kind "guppack" for the update engine (notes of the delta packs, section 12.2): it turns the
 *  generic calls of IContentUpdateStrategy into the block level updater and the delta generator of the pack
 *  library. The service, the publisher and the launcher all register this one class; the types of the pack library
 *  stay in the implementation, none of them is part of this header. Register it with
 *  CContentUpdateRegistry::RegisterGupPackStrategy().
 *
 *  Paths of the VFS are turned into file system paths with VFS::CVFS::GetNativePath(), and the library reaches the
 *  files through its own file access (the native one): a path of a mount that is no directory of the file system is
 *  refused with FAILURE_NOT_NATIVE and the engine fetches the base.
 *
 *  Only the single file layout of a pack is handled: a pack in volumes is not identified (FAILURE_NOT_CONTENT), so the
 *  engine and the publisher treat it as a file. Applying a delta writes the new pack to the output path and changes
 *  nothing else; the installed pack and its volumes are only read.
 */
class GUCEF_PATCHER_EXPORT_CPP CGupPackContentUpdateStrategy : public IContentUpdateStrategy
{
    public:

    explicit CGupPackContentUpdateStrategy( const CGupPackContentUpdateSettings& settings );
    virtual ~CGupPackContentUpdateStrategy();

    virtual const CORE::CString& GetKind( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Identify( VFS::CVFS& vfs, const CORE::CString& vfsPath, CORE::CString& version, CContentUpdateOutcome& outcome ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ApplyDelta( VFS::CVFS& vfs                         ,
                             const CORE::CString& installedVfsPath  ,
                             const CORE::CString& deltaVfsPath      ,
                             const CORE::CString& outputVfsPath     ,
                             CContentUpdateOutcome& outcome ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Recover( VFS::CVFS& vfs, const CORE::CString& installedVfsPath, CContentUpdateOutcome& outcome ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GenerateDelta( VFS::CVFS& vfs                      ,
                                const CORE::CString& baseVfsPath    ,
                                const CORE::CString& newVfsPath     ,
                                const CORE::CString& deltaVfsPath   ,
                                CContentUpdateOutcome& outcome ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool EvaluateMaintenance( VFS::CVFS& vfs, const CORE::CString& installedVfsPath, bool& wanted, CContentUpdateOutcome& outcome ) GUCEF_VIRTUAL_OVERRIDE;

    static const CORE::CString KindName;    /**< "guppack" */

    private:

    CGupPackContentUpdateStrategy( const CGupPackContentUpdateStrategy& src );                  /**< not implemented */
    CGupPackContentUpdateStrategy& operator=( const CGupPackContentUpdateStrategy& src );       /**< not implemented */

    bool MakeNativePath( VFS::CVFS& vfs, const CORE::CString& vfsPath, bool forWriting, CORE::CString& nativePath, CContentUpdateOutcome& outcome ) const;

    CGupPackContentUpdateSettings m_settings;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CGUPPACKCONTENTUPDATESTRATEGY_H ? */
