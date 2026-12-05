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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefPATCHER_IContentUpdateStrategy.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

IContentUpdateStrategy::IContentUpdateStrategy( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

IContentUpdateStrategy::~IContentUpdateStrategy()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
IContentUpdateStrategy::Identify( VFS::CVFS& vfs, const CORE::CString& vfsPath, CORE::CString& version, CContentUpdateOutcome& outcome )
{GUCEF_TRACE;

    return outcome.Fail( CContentUpdateOutcome::FAILURE_UNSUPPORTED, "the strategy of " + GetKind() + " does not identify files" );
}

/*-------------------------------------------------------------------------*/

bool
IContentUpdateStrategy::ApplyDelta( VFS::CVFS& vfs                         ,
                                    const CORE::CString& installedVfsPath  ,
                                    const CORE::CString& deltaVfsPath      ,
                                    const CORE::CString& outputVfsPath     ,
                                    CContentUpdateOutcome& outcome         )
{GUCEF_TRACE;

    return outcome.Fail( CContentUpdateOutcome::FAILURE_UNSUPPORTED, "the strategy of " + GetKind() + " does not apply deltas" );
}

/*-------------------------------------------------------------------------*/

bool
IContentUpdateStrategy::Recover( VFS::CVFS& vfs, const CORE::CString& installedVfsPath, CContentUpdateOutcome& outcome )
{GUCEF_TRACE;

    outcome.Clear();
    outcome.success = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
IContentUpdateStrategy::GenerateDelta( VFS::CVFS& vfs                      ,
                                       const CORE::CString& baseVfsPath    ,
                                       const CORE::CString& newVfsPath     ,
                                       const CORE::CString& deltaVfsPath   ,
                                       CContentUpdateOutcome& outcome      )
{GUCEF_TRACE;

    return outcome.Fail( CContentUpdateOutcome::FAILURE_UNSUPPORTED, "the strategy of " + GetKind() + " does not make deltas" );
}

/*-------------------------------------------------------------------------*/

bool
IContentUpdateStrategy::EvaluateMaintenance( VFS::CVFS& vfs, const CORE::CString& installedVfsPath, bool& wanted, CContentUpdateOutcome& outcome )
{GUCEF_TRACE;

    wanted = false;
    outcome.Clear();
    outcome.success = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
IContentUpdateStrategy::Maintain( VFS::CVFS& vfs, const CORE::CString& installedVfsPath, CContentUpdateOutcome& outcome )
{GUCEF_TRACE;

    return outcome.Fail( CContentUpdateOutcome::FAILURE_UNSUPPORTED, "the strategy of " + GetKind() + " has no maintenance" );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
