/*
 *  AssetWorkbenchLib: the resource locations that stand in when no stage backend is registered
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

#include "AssetWorkbenchLib_CNullStageResourceLocations.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CNullStageResourceLocations&
CNullStageResourceLocations::GetInstance( void )
{GUCEF_TRACE;

    static CNullStageResourceLocations instance;
    return instance;
}

/*-------------------------------------------------------------------------*/

CNullStageResourceLocations::CNullStageResourceLocations( void )
    : CIStageResourceLocations()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CNullStageResourceLocations::~CNullStageResourceLocations()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CNullStageResourceLocations::IsAvailable( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CNullStageResourceLocations::AddLocation( const CORE::CString& group, const CORE::CString& vfsPath, bool recursive )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CNullStageResourceLocations::AddScopedLocation( const CORE::CString& group, const CORE::CString& cookedArea, const CORE::CString& packFolder )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

void
CNullStageResourceLocations::RemoveGroup( const CORE::CString& group )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CNullStageResourceLocations::GroupExists( const CORE::CString& group ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CNullStageResourceLocations::InitialiseGroup( const CORE::CString& group )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CNullStageResourceLocations::Exists( const CORE::CString& group, const CORE::CString& name ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

void
CNullStageResourceLocations::List( const CORE::CString& group, const CORE::CString& pattern, CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CNullStageResourceLocations::Open( const CORE::CString& group, const CORE::CString& name, CORE::CDynamicBuffer& content ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CNullStageResourceLocations::InvalidateListings( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CNullStageResourceLocations::LoadMaterialScriptsNear( const CORE::CString& group, const CORE::CString& fileName )
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CNullStageResourceLocations::LoadCookedMaterialScripts( const CORE::CString& group, const CORE::CString& resourceRoot, const CORE::CString::StringVector& files )
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
