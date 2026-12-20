/*
 *  assetcookerOGRECOMMON: what the cookers of the Ogre lines share: names, script writers and tables without Ogre itself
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CPARTICLEMESHENTRYOUTPUT_H
#include "assetcookerOGRECOMMON_CParticleMeshEntryOutput.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CPARTICLEMESHENTRYOUTPUT_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CPARTICLEMESHENTRYOUTPUT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CParticleMeshEntryOutput::SetMeshFile( const CORE::CString& meshFile )
{GUCEF_TRACE;

    m_meshFile = meshFile;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CParticleMeshEntryOutput::GetMeshFile( void ) const
{GUCEF_TRACE;

    return m_meshFile;
}

/*-------------------------------------------------------------------------*/

bool
CParticleMeshEntryOutput::HasMeshFile( void ) const
{GUCEF_TRACE;

    return !m_meshFile.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

void
CParticleMeshEntryOutput::AddMaterial( const CORE::CString& materialName )
{GUCEF_TRACE;

    m_materials.push_back( materialName );
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CParticleMeshEntryOutput::GetMaterials( void ) const
{GUCEF_TRACE;

    return m_materials;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
