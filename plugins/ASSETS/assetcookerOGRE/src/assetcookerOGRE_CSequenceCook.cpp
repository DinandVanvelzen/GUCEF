/*
 *  assetcookerOGRE: Cooks the level sequences of an asset of the intermediate into .gupseq files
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

#ifndef GUCEF_ASSETCOOKER_OGRE_CSEQUENCECOOK_H
#include "assetcookerOGRE_CSequenceCook.h"
#define GUCEF_ASSETCOOKER_OGRE_CSEQUENCECOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRE_CSEQUENCECOOK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSequenceCook::CSequenceCook( const ASSETCONVERTER::CAssetScene& scene     ,
                              COutputNames& names                          ,
                              const CORE::CString& resourcePath            ,
                              ASSETCONVERTER::CConversionReport& report    )
    : m_scene( scene )
    , m_names( names )
    , m_resourcePath( resourcePath )
    , m_report( report )
    , m_files()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSequenceCook::SetSidecar( const CORE::CDataNode& sidecar )
{GUCEF_TRACE;

    (void) sidecar;
}

/*-------------------------------------------------------------------------*/

bool
CSequenceCook::Cook( const CORE::CString& sceneStem, CDotSceneWriter& dotScene, TFileCallback addFile, void* context )
{GUCEF_TRACE;

    (void) sceneStem;
    (void) dotScene;
    (void) addFile;
    (void) context;
    m_files.clear();
    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "CSequenceCook::Cook: not implemented yet (WS22j)" );
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CSequenceCook::GetFiles( void ) const
{GUCEF_TRACE;

    return m_files;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
