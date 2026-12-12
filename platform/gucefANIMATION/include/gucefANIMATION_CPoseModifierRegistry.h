/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CPOSEMODIFIERREGISTRY_H
#define GUCEF_ANIMATION_CPOSEMODIFIERREGISTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTABSTRACTFACTORY_H
#include "CTAbstractFactory.h"
#define GUCEF_CORE_CTABSTRACTFACTORY_H
#endif /* GUCEF_CORE_CTABSTRACTFACTORY_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef GUCEF_ANIMATION_CIPOSEMODIFIER_H
#include "gucefANIMATION_CIPoseModifier.h"
#define GUCEF_ANIMATION_CIPOSEMODIFIER_H
#endif /* GUCEF_ANIMATION_CIPOSEMODIFIER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The pose modifiers by type name: an abstract factory of CIPoseModifier. The built-in types
 *  "twoBoneIk", "lookAt", "breathing", "springChain", "fullBodyIK" are registered from the start; plugins register factories of their own types
 *  (CORE::CTFactory< CIPoseModifier, CMyType, MT::CMutex >) and unregister them before they unload, once no graph
 *  instance holds a product of theirs. A registration replaces the type of that name. Products are configured with
 *  LoadConfig() after Create(). Observers of GetAbstractFactory() learn of registrations and removals through its
 *  events. The module's registry is owned by CAnimationGlobal. Thread-safe; creating allocates.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CPoseModifierRegistry
{
    public:

    typedef CORE::CTAbstractFactory< CORE::CString, CIPoseModifier, MT::CMutex > TAbstractFactory;
    typedef TAbstractFactory::TFactory TFactory;
    typedef TAbstractFactory::TProductPtr TProductPtr;

    CPoseModifierRegistry( void );

    ~CPoseModifierRegistry();

    /** Adds a type, or replaces the one of that name. The factory stays owned by the caller and must outlive the registration */
    bool RegisterType( const CORE::CString& typeName, TFactory& factory );

    void UnregisterType( const CORE::CString& typeName );

    bool IsRegistered( const CORE::CString& typeName ) const;

    /** The names of the registered types */
    void ObtainTypeNames( CORE::CString::StringSet& typeNames ) const;

    /** A product of the type, NULL for an unknown type */
    TProductPtr Create( const CORE::CString& typeName ) const;

    /** A product of the type configured with the settings; NULL, with the reason, for an unknown type or settings it refuses */
    TProductPtr CreateConfigured( const CORE::CString& typeName, const CORE::CDataNode& settings, CORE::CString& problem ) const;

    /** The abstract factory, for its registration events */
    TAbstractFactory& GetAbstractFactory( void );

    private:

    CPoseModifierRegistry( const CPoseModifierRegistry& src );              /**< not implemented */
    CPoseModifierRegistry& operator=( const CPoseModifierRegistry& src );   /**< not implemented */

    private:

    class CBuiltInFactories;

    CBuiltInFactories* m_builtIn;
    mutable TAbstractFactory m_factory;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CPOSEMODIFIERREGISTRY_H ? */
