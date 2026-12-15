# Wanhive Hub

**Wanhive Hub** is a low-latency C++20 messaging middleware and peer-to-peer overlay network designed for distributed IoT systems and multimedia streaming. Built on an asynchronous `epoll` reactor with preallocated zero-churn memory pools, it routes compact binary frames across edge devices, gateways, and cloud services over TCP/IP and Unix domain sockets.

## Features

* **Asynchronous Event-Driven Core**: Non-blocking `epoll` reactor with preallocated object pools and adaptive congestion control (Incoming Allocation Strategy and Answer-First Priority).
* **Flexible Routing & Multistreaming**: Supports direct point-to-point messaging, topic-based publish-subscribe, and self-organizing Chord DHT overlay clustering.
* **Endpoint Identification & Authentication**: Pluggable authentication supporting both password-based PAKE and passwordless 3072-bit RSA passkeys, backed by PostgreSQL.
* **Domain-Based Access Control**: Subnet-style netmask isolation and group-based traffic segregation across IoT endpoints.
* **Transport & Message Security**: Encrypted communication over **TLS 1.2/1.3**, SHA-256 digital signatures, and forward-looking post-quantum cryptographic primitives (ML-KEM and ML-DSA).

## Package

This package is part of the **Wanhive IoT Platform**.

This package includes

* **Authentication hub**: Facilitates the identification, authentication, and authorization of the IoT endpoints.
* **Overlay hub**: Acts as an intermediary between the IoT endpoints and ensures movement of data between the connected devices.
* **Development files**: For building server and client-side IoT applications.

### Recommended packages

* [Wanhive Pug](https://github.com/wanhive/pug) physical computing library for the Wanhive IoT Platform.
* [Wanhive EndPoint](https://github.com/wanhive/endpoint.java) the IoT endpoint development library written in Java.
* [Wanhive IoT web console](https://github.com/wanhive/webconsole) a web application for the management of users and IoT endpoints.

## Download

### For production use

* [Download the recommended production source archive](https://www.wanhive.com/products/). This project doesn't distribute pre-compiled binaries.
* [Browse all official releases](https://github.com/wanhive/hub/tags).

### For development and testing

You can obtain a clone of this git repository for **testing and development**. If you wish to contribute to this project, see [Contributing](CONTRIBUTING.md).

```
# HTTPS
git clone https://github.com/wanhive/hub.git

# SSH
git clone git@github.com:wanhive/hub.git
```

## Installation

Please refer to the [installation guide](INSTALL.md) for detailed instructions about compiling and installing the Wanhive Hub. [This document](HOWTO-faq.md) answers some of the frequently asked questions.

## Resources

* [CHANGELOG](ChangeLog.md)
