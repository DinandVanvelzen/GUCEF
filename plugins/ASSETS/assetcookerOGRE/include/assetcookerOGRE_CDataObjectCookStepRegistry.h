/*
 *  assetcookerOGRE: GUCEF asset converter plugin: the cooker of the intermediate into Ogre 1.x runtime files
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

#ifndef GUCEF_ASSETCOOKER_OGRE_CDATAOBJECTCOOKSTEPREGISTRY_H
#define GUCEF_ASSETCOOKER_OGRE_CDATAOBJECTCOOKSTEPREGISTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_MACROS_H
#include "assetcookerOGRE_macros.h"
#define GUCEF_ASSETCOOKER_OGRE_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRE_MACROS_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_CIDATAOBJECTCOOKSTEP_H
#include "assetcookerOGRE_CIDataObjectCookStep.h"
#define GUCEF_ASSETCOOKER_OGRE_CIDATAOBJECTCOOKSTEP_H
#endif /* GUCEF_ASSETCOOKER_OGRE_CIDATAOBJECTCOOKSTEP_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The cook steps of the kinds of data objects, by kind. The steps are not owned: the module that registers one keeps it
 *  alive until it takes it back. GetGlobal() is the registry the cooker uses unless it is handed another.
 */
class GUCEF_ASSETCOOKER_OGRE_EXPORT_CPP CDataObjectCookStepRegistry
{
    public:

    CDataObjectCookStepRegistry( void );

    ~CDataObjectCookStepRegistry();

    /** The registry of the process */
    static CDataObjectCookStepRegistry& GetGlobal( void );

    /** Registers a step under its kind, replacing the step of that kind; false for a step without a kind */
    bool Register( CIDataObjectCookStep* step );

    /** Takes the step back (only that one); false when it is not registered */
    bool Unregister( CIDataObjectCookStep* step );

    /** The step of the kind; null when there is none and the generic container is written */
    const CIDataObjectCookStep* Find( const CORE::CString& kind ) const;

    CIDataObjectCookStep* Find( const CORE::CString& kind );

    UInt32 GetCount( void ) const;

    private:

    typedef GUCEF::map< CORE::CString, CIDataObjectCookStep* > TStepMap;

    CDataObjectCookStepRegistry( const CDataObjectCookStepRegistry& src );              /**< not implemented */
    CDataObjectCookStepRegistry& operator=( const CDataObjectCookStepRegistry& src );   /**< not implemented */

    private:

    mutable MT::CMutex m_lock;
    TStepMap m_steps;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRE_CDATAOBJECTCOOKSTEPREGISTRY_H ? */
