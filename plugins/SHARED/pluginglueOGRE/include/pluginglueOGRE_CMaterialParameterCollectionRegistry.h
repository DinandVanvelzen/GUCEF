/*
 *  pluginglueOGRE: the run time values of the material parameter collections and the clock of the material graphs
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreFrameListener.h"

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MATERIAL_CMATERIALPARAMETERCOLLECTION_H
#include "gucefMATERIAL_CMaterialParameterCollection.h"
#define GUCEF_MATERIAL_CMATERIALPARAMETERCOLLECTION_H
#endif /* GUCEF_MATERIAL_CMATERIALPARAMETERCOLLECTION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The one store of the values that material graphs read at run time: the parameters of the material parameter
 *  collections, keyed by the collection (the resource of its ".gupmpc" file, or a reserved name) and the parameter name,
 *  and the clock of the 'time' op. A cooked ".gupmpc" gives the defaults (Load); the game, the scene look and the wind
 *  write values. The reserved collection "gucef:wind" holds the wind of CWindSettings. A value is four floats; a scalar
 *  is the first of them.
 *
 *  The clock has a real time and a game time in seconds, and the game seconds of the last frame (the game delta: the 'time' op
 *  with the kind delta). As a frame listener of the Ogre Root it advances both by the
 *  time of every frame while IsAdvancingWithFrames() (the default), which is the game delta; SetTime(), SetGameTime(), SetGameDelta() and Advance() set it
 *  directly (tests switch the advance with frames off). Owned by COgreGlobal; thread safe.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CMaterialParameterCollectionRegistry : public Ogre::FrameListener
{
    public:

    /** The reserved collection of the wind: "gucef:wind" */
    static const char* const WindCollectionName;

    CMaterialParameterCollectionRegistry( void );

    virtual ~CMaterialParameterCollectionRegistry();

    /** Loads the defaults of a ".gupmpc.<codec>" resource of the Ogre resource groups under its resource name; values already set stay */
    bool Load( const CORE::CString& resourceName, CORE::CString& problem, const CORE::CString& group = CORE::CString() );

    /** Takes the defaults of a collection document under a name; values already set stay */
    void Load( const CORE::CString& collectionName, const MATERIAL::CMaterialParameterCollection& collection );

    void SetScalar( const CORE::CString& collectionName, const CORE::CString& parameterName, Float32 value );

    void SetVector( const CORE::CString& collectionName, const CORE::CString& parameterName, const Float32 value[ 4 ] );

    /** The value of a parameter; false (and 'value' unchanged) when the registry has none */
    bool GetValue( const CORE::CString& collectionName, const CORE::CString& parameterName, Float32 value[ 4 ] ) const;

    /** Grows with every change of a value, so a reader can see that nothing changed */
    UInt32 GetRevision( void ) const;

    void SetTime( Float64 seconds );
    Float64 GetTime( void ) const;

    void SetGameTime( Float64 seconds );
    Float64 GetGameTime( void ) const;

    /** The game seconds of the last frame; Advance() sets it */
    void SetGameDelta( Float64 seconds );
    Float64 GetGameDelta( void ) const;

    /** Advances the real and the game time; the seconds are the game delta */
    void Advance( Float64 seconds );

    void SetIsAdvancingWithFrames( bool isAdvancing );
    bool IsAdvancingWithFrames( void ) const;

    virtual bool frameStarted( const Ogre::FrameEvent& evt ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CMaterialParameterCollectionRegistry( const CMaterialParameterCollectionRegistry& src );              /**< not implemented */
    CMaterialParameterCollectionRegistry& operator=( const CMaterialParameterCollectionRegistry& src );   /**< not implemented */

    typedef GUCEF::map< CORE::CString, MATERIAL::CMaterialParameterCollection::SVector > TValueMap;

    static CORE::CString MakeKey( const CORE::CString& collectionName, const CORE::CString& parameterName );

    TValueMap m_values;
    UInt32 m_revision;
    Float64 m_time;
    Float64 m_gameTime;
    Float64 m_gameDelta;
    bool m_isAdvancingWithFrames;
    MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H ? */
