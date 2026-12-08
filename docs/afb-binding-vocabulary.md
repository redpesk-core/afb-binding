# Vocabulary for bindings

## Binding

A micro-service using the current API. Such a service is included in
a system in a flexible way, mainly managed outside of it.

Bindings made for serving can have specific entry points called after
initialization and before serving.

## Event

Messages with data propagated from the services to the client and not expecting
any reply.

The current implementation allows to send events to either all clients (broadcast)
or only to clients that are interested in the events.

## Level of assurance (LOA)

This level, ranging from 0 to 3, represents the level of
assurance that the services can expect from the session.

The higher the LOA, the more trusted the session is. The framework can set and
test LOA per session and per API. When testing the LOA, the test passes if the
current value of the LOA is equal to or greater than the required value.

## Request

A request is an invocation by a client to a binding method using a message
transferred through a protocol.

## Reply/Response

This is a message sent to client as the result of the request.

## Service

Services are made of bindings running on a binder.
The binder is in charge of connecting services and applications.
A service can serve many clients.

The framework establishes connection between the services and the clients.
Using sockets currently but other protocols are considered.

The term of service is tightly bound to the notion of API.

## Session

A session is meant to be the unique instance context of a client,
which identifies that instance across requests.

When a session is closed or disappears, data attached to that session
are released.
