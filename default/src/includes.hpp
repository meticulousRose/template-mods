#pragma once

{%- if comments -%}
/**
 * Include the C++ standard library.
 */
{% endif -%}
#include "all.hpp"

{%- if comments -%}
/**
 * Include the Geode headers.
 */
{% endif -%}
#include <Geode/Geode.hpp>

{% if comments %}
/**
 * Brings cocos2d and all Geode namespaces to the current scope.
 */
{%- endif %}
using namespace geode::prelude;
