/*
 *  pluginglueOGRE: Generic GUCEF Ogre 'glue' module for functionality shared between plugins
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTLIBRARY_H
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTLIBRARY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTDEFINITION_H
#include "pluginglueOGRE_CEffectDefinition.h"
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTDEFINITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTDEFINITION_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The effect definitions an application knows, by id. Files are read through the VFS with the JSON DataNode codec.
 *  A later definition with the same id replaces the earlier one (a pack overriding a base pack); LoadFile() and
 *  LoadDirectory() report which ids they replaced. Not thread safe: fill it on one thread, then read it from the thread
 *  that plays effects. Definitions are shared and immutable, so a player keeps playing a replaced one until it ends.
 */
class GUCEF_PLUGINGLUE_OGRELINE_EXPORT_CPP CEffectLibrary
{
    public:

    typedef GUCEF::vector< CORE::CString > TStringVector;

    CEffectLibrary( void );
    ~CEffectLibrary();

    /** Adds or replaces a definition; false for an invalid one (the problem is logged) */
    bool Add( const CEffectDefinition& definition );
    bool Add( const TEffectDefinitionPtr& definition );

    bool Remove( const CORE::CString& id );
    void Clear( void );

    /** A NULL pointer when the id is unknown */
    TEffectDefinitionPtr Find( const CORE::CString& id ) const;

    bool Contains( const CORE::CString& id ) const;
    UInt32 GetCount( void ) const;
    void GetIds( TStringVector& ids ) const;

    /** Reads one ".gupvfx" file at a VFS path. 'replaced' (when given) is set when it replaced a definition */
    bool LoadFile( const CORE::CString& vfsPath, bool* replaced = GUCEF_NULL );

    /** Reads every ".gupvfx" file below a VFS directory; returns the number read and adds the paths that failed to 'failed' */
    UInt32 LoadDirectory( const CORE::CString& vfsDir, bool recursive, TStringVector* failed = GUCEF_NULL );

    /** Writes a definition as a ".gupvfx" file at a VFS path */
    static bool SaveFile( const CEffectDefinition& definition, const CORE::CString& vfsPath );

    /** Reads a definition from a DataNode document or from JSON text, without adding it */
    static bool ReadDefinition( const CORE::CDataNode& document, CEffectDefinition& definition );
    static bool ReadDefinitionFromJson( const CORE::CString& json, CEffectDefinition& definition );
    static bool WriteDefinitionToJson( const CEffectDefinition& definition, CORE::CString& json );

    private:

    CEffectLibrary( const CEffectLibrary& src );                /**< not implemented */
    CEffectLibrary& operator=( const CEffectLibrary& src );     /**< not implemented */

    typedef GUCEF::map< CORE::CString, TEffectDefinitionPtr > TDefinitionMap;
    TDefinitionMap m_definitions;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTLIBRARY_H ? */
