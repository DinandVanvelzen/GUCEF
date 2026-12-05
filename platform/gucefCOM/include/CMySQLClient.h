/*
 *  gucefCOM: GUCEF module providing communication implementations 
 *  for standardized protocols
 *
 *  Copyright (C) 1998 - 2020.  Dinand Vanvelzen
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

#ifndef CMYSQLCLIENT_H
#define CMYSQLCLIENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"             /* mutex used for threadsafety */
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef CTCPCLIENTSOCKET_H
#include "CTCPClientSocket.h"	     /* TCP Client socket */
#define CTCPCLIENTSOCKET_H
#endif /* CTCPCLIENTSOCKET_H ? */

#ifndef CDBQUERY_H
#include "CDBQuery.h"           /* query class used to store query results */
#define CDBQUERY_H
#endif /* CDBQUERY_H */

#ifndef GUCEFCOM_MACROS_H
#include "gucefCOM_macros.h"
#define GUCEFCOM_MACROS_H
#endif /* GUCEFCOM_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COM {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *      Forward declaration of an event handling interface class for the
 *      CMySQLClient class.
 */
class CMySQLClientInterface;

/*--------------------------------------------------------------------------*/

/**
 *      Easy to use MySQL client built on top of a TCP client socket interface.
 *      The client is threadsafe, but it should be noted that the client should
 *      only be accessed from created threads OR from the main application
 *      thread. Otherwise a problem could arise out of the fact that the
 *      main application thread does the network event processing.
 */
class GUCEF_COM_PUBLIC_CPP CMySQLClient : public CORE::CObservingNotifier
{
	public:
	
        /**
         *	Set of MySQL client connection states
         */
        typedef enum
        {
                MYSQL_CONNECTION_FAILED ,
                MYSQL_CONNECTED         ,
                MYSQL_CONNECTING        ,
                MYSQL_DISCONNECTED
        } TMySQLCCState;	

        /**
         *      Attempt to connect to a MySQL server which is specified by ip_address
         *      and port using the username and password provided to connected to the
         *      given database on the given TCP client_socket.
         */
        bool ConnectTo( const CORE::CString& address                         ,
                        UInt16 port = 3306                                   ,
                        const CORE::CString& username = "Administrator"      ,
                        const CORE::CString& password = CORE::CString::Empty ,
                        const CORE::CString& database = CORE::CString::Empty );

        /**
         *      Disconnect from server.
         */
        void Disconnect( void );

        /**
         *      Returns a enum value indicating the current connection state of
         *      the MySQL client.
         */
        TMySQLCCState Connection_State( void ) const  { return mysql_connection_state; }

        /**
         *      The following member function returns the last MySQL error
         *      in numerical form.
         */
        UInt16 MySQL_Error_Number( void ) const { return mysql_error_number; }

        /**
         *      The following member function returns the last MySQL error
         *      in more human readable string form. Note that the returned
         *      value can also be NULL if no error occurred.
         */
        CORE::CString GetError( void ) const;

        /**
         *      Resets the MySQL error string to NULL.
         */
        void Clear_MySQL_Error( void ) { mysql_error = GUCEF_NULL; }

        /**
         *      Send a MySQL query to the server. The resulting data will be
         *      written into cdbquery when it is received. Note that if you need
         *      the data after calling a query instead of delta T later then
         *      you should use Query_And_Wait(). This member function will return
         *      false if another query is already active or if there was a problem
         *      transmitting the query.
         */
        bool Query( CDBQuery &cdbquery                   ,
                    const GUCEF::CORE::CString& sqlquery );

        /**
         *      Send a MySQL query to the server. The resulting data will be
         *      written into cdbquery when it is received. Note that this member
         *      function will not return until data is received from the server
         *      or the given timeout is reached.
         *      Note that the primary application thread does the
         *      initial network messaging so don't call this member function
         *      from the main application thread !!!. if timeout < 0 then no
         *      timeout will be used.         
         */
        bool QueryAndWait( CDBQuery &cdbquery          ,
                             const GUCEF::CORE::CString& ,
                             Int32 timeout               );

        /**
         *      Returns whether there currently is an active query.
         */
        bool Query_Busy( void ) const;

        /**
         *      Returns the currently linked interface.
         */
        CMySQLClientInterface* GetInterface( void ) const;

        /**
         *      Sets the new event handling interface.
         *      Note that the interface can only be set if there is no active
         *      query. 
         */
        bool SetInterface( CMySQLClientInterface *new_iface );

        /**
         *      Default constructor, we just init some vars
         */
        CMySQLClient( bool blocking );

        /**
         *      Destructor, cleanup any allocated storage space
         */
        virtual ~CMySQLClient( void );
        
	private:
	
        /**
         *      Event handler called when we are about to connect to a server
         */
        virtual void OnConnecting( COMCORE::CTCPClientSocket &socket );

        /**
         *      Event handler called when we have successfully connected to
         *      a server socket.
         */
        virtual void OnConnected( COMCORE::CTCPClientSocket &socket );

        /**
         *      Event handler called when have lost the connection.
         *      The socket is now closed.
         */
        virtual void OnDisconnect( COMCORE::CTCPClientSocket &socket );

        /**
         *      Event handler called when a socket error occurred.
         */
        virtual void OnError( COMCORE::CTCPClientSocket &socket );        

        /**
         *	Handler for data we receive on the TCP client socket 
         */
        virtual void OnRead( COMCORE::CTCPClientSocket &clientsocket ,
                             const char *data                        ,
                             UInt32 length                           ,
                             UInt32 &keepbytes                       );	
	
        CORE::CString mysql_server_version;
        CORE::CString mysql_ssl_salt;
        CORE::CString mysql_server_ip_address;
        CORE::CString mysql_username;
        CORE::CString mysql_password;
        CORE::CString mysql_database;
        CORE::CString mysql_error;
        UInt8 mysql_protocol_version, mysql_charset;
        UInt16 mysql_server_capabilities, mysql_status, mysql_client_capabilities, mysql_error_number;
        UInt32 mysql_thread_id, incoming_length, mysql_server_port;
        TMySQLCCState mysql_connection_state;
        CDBQuery *query;
        MT::CMutex lock;
        COMCORE::CTCPClientSocket socket;
        CMySQLClientInterface *iface;
        bool query_busy;

        CMySQLClient(); /* we need to now whether to use blocking  */
        CMySQLClient& operator=( const CMySQLClient &src ); /* this operator makes no sense for this class */
        bool Login( const char *data, UInt32 length );        
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COM */
}; /* namespace GUCEF */

/*--------------------------------------------------------------------------*/

#endif /* CMYSQLCLIENT_H ? */

/* Original version contributed by Logan */
