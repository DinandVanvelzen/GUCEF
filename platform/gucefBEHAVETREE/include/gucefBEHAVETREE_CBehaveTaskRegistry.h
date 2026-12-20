/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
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

#ifndef GUCEF_BEHAVETREE_CBEHAVETASKREGISTRY_H
#define GUCEF_BEHAVETREE_CBEHAVETASKREGISTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_BEHAVETREE_CIEXTERNALTASKHANDLER_H
#include "gucefBEHAVETREE_CIExternalTaskHandler.h"
#define GUCEF_BEHAVETREE_CIEXTERNALTASKHANDLER_H
#endif /* GUCEF_BEHAVETREE_CIEXTERNALTASKHANDLER_H ? */

#ifndef GUCEF_BEHAVETREE_CIEXTERNALDECORATORHANDLER_H
#include "gucefBEHAVETREE_CIExternalDecoratorHandler.h"
#define GUCEF_BEHAVETREE_CIEXTERNALDECORATORHANDLER_H
#endif /* GUCEF_BEHAVETREE_CIEXTERNALDECORATORHANDLER_H ? */

#ifndef GUCEF_BEHAVETREE_CIEXTERNALSERVICEHANDLER_H
#include "gucefBEHAVETREE_CIExternalServiceHandler.h"
#define GUCEF_BEHAVETREE_CIEXTERNALSERVICEHANDLER_H
#endif /* GUCEF_BEHAVETREE_CIEXTERNALSERVICEHANDLER_H ? */

#ifndef GUCEF_BEHAVETREE_CIEXTERNALCOMPOSITEHANDLER_H
#include "gucefBEHAVETREE_CIExternalCompositeHandler.h"
#define GUCEF_BEHAVETREE_CIEXTERNALCOMPOSITEHANDLER_H
#endif /* GUCEF_BEHAVETREE_CIEXTERNALCOMPOSITEHANDLER_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVEBUILTINTASKS_H
#include "gucefBEHAVETREE_CBehaveBuiltInTasks.h"
#define GUCEF_BEHAVETREE_CBEHAVEBUILTINTASKS_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEBUILTINTASKS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The handlers that the game registers for the external tasks, decorators, services and composites of behavior trees, by class
 *  name. The class names of CBehaveBuiltInTasks have a handler already, one that is registered for them replaces it.
 *  The registry does not own the handlers: a handler stays alive while it is registered.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBehaveTaskRegistry
{
    public:

    CBehaveTaskRegistry( void );

    ~CBehaveTaskRegistry();

    /** Registers the handler for the class name, a handler that was registered for it is replaced */
    bool RegisterTask( const CString& className, CIExternalTaskHandler* handler );

    bool UnregisterTask( const CString& className );

    CIExternalTaskHandler* FindTask( const CString& className ) const;

    bool RegisterDecorator( const CString& className, CIExternalDecoratorHandler* handler );

    bool UnregisterDecorator( const CString& className );

    CIExternalDecoratorHandler* FindDecorator( const CString& className ) const;

    bool RegisterService( const CString& className, CIExternalServiceHandler* handler );

    bool UnregisterService( const CString& className );

    CIExternalServiceHandler* FindService( const CString& className ) const;

    bool RegisterComposite( const CString& className, CIExternalCompositeHandler* handler );

    bool UnregisterComposite( const CString& className );

    CIExternalCompositeHandler* FindComposite( const CString& className ) const;

    /**
     *  Remembers that a missing handler of the kind ( "task", "decorator", "service" or "composite" ) and class name was reported.
     *  @return true the first time for a kind and class name, so that a missing handler is logged once
     */
    bool MarkMissingReported( const CString& kind, const CString& className );

    private:

    CBehaveTaskRegistry( const CBehaveTaskRegistry& src );              /**< not implemented, no need */
    CBehaveTaskRegistry& operator=( const CBehaveTaskRegistry& src );   /**< not implemented, no need */

    typedef GUCEF::map< CString, CIExternalTaskHandler* >       TTaskHandlerMap;
    typedef GUCEF::map< CString, CIExternalDecoratorHandler* >  TDecoratorHandlerMap;
    typedef GUCEF::map< CString, CIExternalServiceHandler* >    TServiceHandlerMap;
    typedef GUCEF::map< CString, CIExternalCompositeHandler* >  TCompositeHandlerMap;
    typedef GUCEF::set< CString >                               TStringSet;

    TTaskHandlerMap m_tasks;
    TDecoratorHandlerMap m_decorators;
    TServiceHandlerMap m_services;
    TCompositeHandlerMap m_composites;
    mutable CBehaveBuiltInTasks m_builtInTasks;    /**< holds no state */
    TStringSet m_reportedMissing;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBEHAVETASKREGISTRY_H ? */
