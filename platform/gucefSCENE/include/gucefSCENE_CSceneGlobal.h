/*
 *  gucefSCENE: GUCEF unified entity, component, hierarchy, and prefab scene model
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

#ifndef GUCEF_SCENE_CSCENEGLOBAL_H
#define GUCEF_SCENE_CSCENEGLOBAL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_SCENE_CCOMPONENTSCHEMA_H
#include "gucefSCENE_CComponentSchema.h"
#define GUCEF_SCENE_CCOMPONENTSCHEMA_H
#endif /* GUCEF_SCENE_CCOMPONENTSCHEMA_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SCENE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Process-wide registry host for gucefSCENE component schemas.
 *  Note: worlds (CTSceneWorld) are NEVER global singletons; multiple worlds coexist freely.
 */
class GUCEF_SCENE_PUBLIC_CPP CSceneGlobal
{
    public:

    static CSceneGlobal* Instance( void );
    static void Deinstance( void );

    CComponentRegistry& GetComponentRegistry( void ) { return m_registry; }
    const CComponentRegistry& GetComponentRegistry( void ) const { return m_registry; }

    private:

    CSceneGlobal( void );
    ~CSceneGlobal();
    CSceneGlobal( const CSceneGlobal& src );
    CSceneGlobal& operator=( const CSceneGlobal& src );

    void RegisterStandardComponents( void );

    CComponentRegistry m_registry;
    static CSceneGlobal* g_instance;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace SCENE */
} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SCENE_CSCENEGLOBAL_H ? */
