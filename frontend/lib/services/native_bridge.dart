import 'dart:ffi';
import 'dart:io';

import 'package:ffi/ffi.dart';

typedef _AssessRiskNative = Int32 Function(Int32, Int32, Int32, Int32, Int32);
typedef _AssessRiskDart = int Function(int, int, int, int, int);

typedef _CalcTwoNative = Int32 Function(Int32, Int32);
typedef _CalcTwoDart = int Function(int, int);

typedef _CalcPctNative = Double Function(Int32, Int32);
typedef _CalcPctDart = double Function(int, int);

typedef _DecisionNative = Pointer<Utf8> Function(Int32);
typedef _DecisionDart = Pointer<Utf8> Function(int);

class NativeBridge {
  static DynamicLibrary? _lib;
  static bool _attempted = false;

  static DynamicLibrary? _open() {
    if (_attempted) return _lib;
    _attempted = true;
    try {
      if (Platform.isAndroid) {
        _lib = DynamicLibrary.open('libflooda_native.so');
      } else if (Platform.isWindows) {
        _lib = DynamicLibrary.open('flooda_native.dll');
      }
    } catch (_) {
      _lib = null;
    }
    return _lib;
  }

  static bool get isNativeLoaded => _open() != null;

  static int assessFloodRisk(List<bool> answers) {
    final a = List<int>.generate(
      5,
      (i) => (i < answers.length && answers[i]) ? 1 : 0,
    );
    final lib = _open();
    if (lib != null) {
      final fn = lib.lookupFunction<_AssessRiskNative, _AssessRiskDart>(
        'flooda_assess_risk',
      );
      return fn(a[0], a[1], a[2], a[3], a[4]);
    }
    final score = a.fold<int>(0, (s, v) => s + v);
    if (score >= 4) return 2;
    if (score >= 2) return 1;
    return 0;
  }

  static int calcWaterLiters(int people, int days) {
    final lib = _open();
    if (lib != null) {
      final fn = lib.lookupFunction<_CalcTwoNative, _CalcTwoDart>(
        'flooda_calc_water_liters',
      );
      return fn(people, days);
    }
    return 3 * people.clamp(1, 15) * days.clamp(1, 7);
  }

  static double calcFoodKg(int people, int days) {
    final lib = _open();
    if (lib != null) {
      final fn = lib.lookupFunction<_CalcTwoNative, _CalcTwoDart>(
        'flooda_calc_food_tenths_kg',
      );
      return fn(people, days) / 10.0;
    }
    return (6 * people.clamp(1, 15) * days.clamp(1, 7)) / 10.0;
  }

  static double calcReadinessPct(int completed, int total) {
    final lib = _open();
    if (lib != null) {
      final fn = lib.lookupFunction<_CalcPctNative, _CalcPctDart>(
        'flooda_calc_readiness_pct',
      );
      return fn(completed, total);
    }
    if (total <= 0) return 0.0;
    return (completed.clamp(0, total) * 100.0) / total;
  }

  static String decisionGuidance(int situationIndex) {
    final lib = _open();
    if (lib != null) {
      final fn = lib.lookupFunction<_DecisionNative, _DecisionDart>(
        'flooda_decision_guidance',
      );
      return fn(situationIndex).toDartString();
    }
    const fallback = [
      '1. Switch off main MCB & LPG regulator.\n2. Grab Go-Bag & waterproof IDs.\n3. Move to upper floor or relief camp.',
      '1. Move to open terrace/roof.\n2. Signal rescue with bright cloth & whistle.\n3. Call 112 or NDRF 1078 with landmark.',
      '1. Stop immediately — Turn Around, Don\'t Drown.\n2. Take high-ground detour.\n3. Exit stalled car if water rises.',
      '1. Stay at least 10 meters away.\n2. Warn others not to step into water.\n3. Call 112 and electricity board.',
      '1. Boil drinking water for 1+ minute.\n2. Have an electrician inspect wet wiring.\n3. Wear boots & gloves while cleaning.',
      '1. Charge phones & 10,000mAh power bank.\n2. Clear roof/street drains.\n3. Store 3L/person/day drinking water.',
    ];
    return fallback[situationIndex.clamp(0, 5)];
  }
}
