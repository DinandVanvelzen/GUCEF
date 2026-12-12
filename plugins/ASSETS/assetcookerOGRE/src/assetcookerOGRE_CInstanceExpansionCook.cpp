/*
 *  assetcookerOGRE: Cooks instance batches into plain DotScene nodes for loaders that know nothing of .gupinst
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

#ifndef GUCEF_ASSETCOOKER_OGRE_CINSTANCEEXPANSIONCOOK_H
#include "assetcookerOGRE_CInstanceExpansionCook.h"
#define GUCEF_ASSETCOOKER_OGRE_CINSTANCEEXPANSIONCOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRE_CINSTANCEEXPANSIONCOOK_H ? */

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

const UInt32 CInstanceExpansionCook::DefaultChunkInstances;
const UInt32 CInstanceExpansionCook::DefaultManagerBatchSize;

/*-------------------------------------------------------------------------*/

CInstanceExpansionCook::SSettings::SSettings( void )
    : output( OUTPUT_BATCHES )
    , method( METHOD_ENTITIES )
    , cellSize( 64.0f )
    , chunkInstances( DefaultChunkInstances )
    , technique( "HWInstancingBasic" )
    , managerBatchSize( DefaultManagerBatchSize )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInstanceExpansionCook::CInstanceExpansionCook( const ASSETCONVERTER::CAssetScene& scene     ,
                                                COutputNames& names                          ,
                                                const CORE::CString& resourcePath            ,
                                                ASSETCONVERTER::CConversionReport& report    )
    : m_scene( scene )
    , m_names( names )
    , m_resourcePath( resourcePath )
    , m_report( report )
    , m_settings()
    , m_files()
    , m_manifestFile()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CInstanceExpansionCook::SetSettings( const CORE::CDataNode& cookSettings )
{GUCEF_TRACE;

    (void) cookSettings;
}

/*-------------------------------------------------------------------------*/

const CInstanceExpansionCook::SSettings&
CInstanceExpansionCook::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

bool
CInstanceExpansionCook::IsBatchFileWanted( void ) const
{GUCEF_TRACE;

    return OUTPUT_EXPANDED != m_settings.output;
}

/*-------------------------------------------------------------------------*/

bool
CInstanceExpansionCook::IsExpansionWanted( void ) const
{GUCEF_TRACE;

    return OUTPUT_BATCHES != m_settings.output;
}

/*-------------------------------------------------------------------------*/

bool
CInstanceExpansionCook::Cook( const CORE::CString::StringVector& materialNames, CDotSceneWriter& dotScene, TFileCallback addFile, void* context )
{GUCEF_TRACE;

    (void) materialNames;
    (void) dotScene;
    (void) addFile;
    (void) context;
    m_files.clear();
    m_manifestFile = CORE::CString::Empty;
    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "CInstanceExpansionCook::Cook: not implemented yet (WS22f)" );
    return false;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CInstanceExpansionCook::GetFiles( void ) const
{GUCEF_TRACE;

    return m_files;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CInstanceExpansionCook::GetManifestFile( void ) const
{GUCEF_TRACE;

    return m_manifestFile;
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
