import 'package:flutter/material.dart';
import 'package:flutter/services.dart';

import '../models/flooda_models.dart';
import '../services/native_bridge.dart';
import '../services/storage_service.dart';

class SearchScreen extends StatefulWidget {
  final List<SafetyTip> tips;
  const SearchScreen({super.key, required this.tips});

  @override
  State<SearchScreen> createState() => _SearchScreenState();
}

class _SearchScreenState extends State<SearchScreen> {
  String _query = '';

  @override
  Widget build(BuildContext context) {
    final q = _query.trim().toLowerCase();
    final matches = q.isEmpty
        ? <SafetyTip>[]
        : widget.tips
              .where(
                (t) =>
                    t.title.toLowerCase().contains(q) ||
                    t.category.toLowerCase().contains(q) ||
                    t.guidance.toLowerCase().contains(q) ||
                    t.practicalExample.toLowerCase().contains(q),
              )
              .toList();

    return Scaffold(
      appBar: AppBar(title: const Text('Search Safety Info')),
      body: ListView(
        padding: const EdgeInsets.all(16),
        children: [
          TextField(
            autofocus: true,
            decoration: InputDecoration(
              hintText: 'Search: water, power, ndrf, boil, roof...',
              prefixIcon: const Icon(Icons.search),
              filled: true,
              fillColor: Colors.white,
              border: OutlineInputBorder(
                borderRadius: BorderRadius.circular(14),
              ),
            ),
            onChanged: (v) => setState(() => _query = v),
          ),
          const SizedBox(height: 14),
          if (q.isEmpty)
            const Card(
              child: Padding(
                padding: EdgeInsets.all(16),
                child: Text(
                  'Type any keyword above (e.g., water, power, ndrf, documents).',
                ),
              ),
            )
          else if (matches.isEmpty)
            const Card(
              child: Padding(
                padding: EdgeInsets.all(16),
                child: Text('No matching safety tips found.'),
              ),
            )
          else
            ...matches.map(
              (t) => Card(
                margin: const EdgeInsets.only(bottom: 12),
                child: Padding(
                  padding: const EdgeInsets.all(14),
                  child: Column(
                    crossAxisAlignment: CrossAxisAlignment.start,
                    children: [
                      Text(
                        t.title,
                        style: const TextStyle(
                          fontWeight: FontWeight.bold,
                          fontSize: 15,
                        ),
                      ),
                      const SizedBox(height: 6),
                      Text(
                        t.guidance,
                        style: TextStyle(color: Colors.grey.shade700),
                      ),
                      const SizedBox(height: 8),
                      Container(
                        padding: const EdgeInsets.all(10),
                        decoration: BoxDecoration(
                          color: const Color(0xFFE3F2FD),
                          borderRadius: BorderRadius.circular(10),
                        ),
                        child: Text(
                          'Example: ${t.practicalExample}',
                          style: const TextStyle(
                            color: Color(0xFF0D47A1),
                            fontSize: 13,
                          ),
                        ),
                      ),
                    ],
                  ),
                ),
              ),
            ),
        ],
      ),
    );
  }
}

class AnalyticsScreen extends StatelessWidget {
  final List<ChecklistItem> checklist;
  const AnalyticsScreen({super.key, required this.checklist});

  @override
  Widget build(BuildContext context) {
    final Map<String, List<ChecklistItem>> byCat = {};
    for (final item in checklist) {
      byCat.putIfAbsent(item.category, () => []).add(item);
    }
    final pendingHigh = checklist
        .where((e) => !e.completed && e.priority == 'HIGH')
        .toList();

    return Scaffold(
      appBar: AppBar(title: const Text('Readiness Report')),
      body: ListView(
        padding: const EdgeInsets.all(16),
        children: [
          Card(
            child: Padding(
              padding: const EdgeInsets.all(16),
              child: Column(
                crossAxisAlignment: CrossAxisAlignment.start,
                children: [
                  const Text(
                    'Category Readiness Breakdown',
                    style: TextStyle(fontWeight: FontWeight.bold, fontSize: 16),
                  ),
                  const SizedBox(height: 12),
                  ...byCat.entries.map((e) {
                    final done = e.value.where((x) => x.completed).length;
                    final total = e.value.length;
                    final pct = total == 0 ? 0.0 : done / total;
                    return Padding(
                      padding: const EdgeInsets.only(bottom: 12),
                      child: Column(
                        crossAxisAlignment: CrossAxisAlignment.start,
                        children: [
                          Row(
                            mainAxisAlignment: MainAxisAlignment.spaceBetween,
                            children: [
                              Text(
                                e.key,
                                style: const TextStyle(
                                  fontWeight: FontWeight.w600,
                                ),
                              ),
                              Text(
                                '$done/$total (${(pct * 100).toStringAsFixed(0)}%)',
                              ),
                            ],
                          ),
                          const SizedBox(height: 6),
                          ClipRRect(
                            borderRadius: BorderRadius.circular(8),
                            child: LinearProgressIndicator(
                              value: pct,
                              minHeight: 10,
                              backgroundColor: const Color(0xFFE3F2FD),
                              color: pct >= 0.8
                                  ? Colors.green
                                  : (pct >= 0.45 ? Colors.orange : Colors.red),
                            ),
                          ),
                        ],
                      ),
                    );
                  }),
                ],
              ),
            ),
          ),
          const SizedBox(height: 12),
          Card(
            child: Padding(
              padding: const EdgeInsets.all(16),
              child: Column(
                crossAxisAlignment: CrossAxisAlignment.start,
                children: [
                  const Text(
                    'Pending High-Priority Tasks',
                    style: TextStyle(
                      fontWeight: FontWeight.bold,
                      fontSize: 16,
                      color: Colors.red,
                    ),
                  ),
                  const SizedBox(height: 8),
                  if (pendingHigh.isEmpty)
                    const Text(
                      'All HIGH-priority tasks are completed!',
                      style: TextStyle(
                        color: Colors.green,
                        fontWeight: FontWeight.w600,
                      ),
                    )
                  else
                    ...pendingHigh.map(
                      (e) => Padding(
                        padding: const EdgeInsets.symmetric(vertical: 4),
                        child: Text('• ${e.task}'),
                      ),
                    ),
                ],
              ),
            ),
          ),
        ],
      ),
    );
  }
}

class ContactsView extends StatelessWidget {
  final List<EmergencyContact> contacts;
  const ContactsView({super.key, required this.contacts});

  @override
  Widget build(BuildContext context) {
    return ListView.builder(
      padding: const EdgeInsets.all(16),
      itemCount: contacts.length,
      itemBuilder: (context, i) {
        final c = contacts[i];
        return Card(
          margin: const EdgeInsets.only(bottom: 10),
          child: ListTile(
            leading: Container(
              width: 62,
              height: 44,
              alignment: Alignment.center,
              decoration: BoxDecoration(
                color: Colors.red.shade50,
                borderRadius: BorderRadius.circular(12),
              ),
              child: Text(
                c.number,
                style: TextStyle(
                  color: Colors.red.shade700,
                  fontWeight: FontWeight.bold,
                  fontSize: 16,
                ),
              ),
            ),
            title: Text(
              '${c.service} (${c.scope})',
              style: const TextStyle(fontWeight: FontWeight.bold, fontSize: 14),
            ),
            subtitle: Text(c.whenToCall),
          ),
        );
      },
    );
  }
}

class QuizView extends StatefulWidget {
  final List<QuizQuestion> questions;
  final int bestScore;
  final Future<void> Function(int last, int best) onCompleted;

  const QuizView({
    super.key,
    required this.questions,
    required this.bestScore,
    required this.onCompleted,
  });

  @override
  State<QuizView> createState() => _QuizViewState();
}

class _QuizViewState extends State<QuizView> {
  int _idx = 0;
  int _score = 0;
  int? _selected;
  bool _finished = false;

  @override
  Widget build(BuildContext context) {
    if (_finished) {
      final total = widget.questions.length;
      final pct = total == 0 ? 0.0 : (_score * 100.0 / total);
      final best = _score > widget.bestScore ? _score : widget.bestScore;
      return Center(
        child: Padding(
          padding: const EdgeInsets.all(20),
          child: Card(
            child: Padding(
              padding: const EdgeInsets.all(24),
              child: Column(
                mainAxisSize: MainAxisSize.min,
                children: [
                  const Text(
                    'Quiz Completed!',
                    style: TextStyle(
                      fontSize: 20,
                      fontWeight: FontWeight.bold,
                      color: Color(0xFF1976D2),
                    ),
                  ),
                  const SizedBox(height: 12),
                  Text(
                    '$_score / $total',
                    style: TextStyle(
                      fontSize: 38,
                      fontWeight: FontWeight.bold,
                      color: pct >= 80
                          ? Colors.green
                          : (pct >= 50 ? Colors.orange : Colors.red),
                    ),
                  ),
                  const SizedBox(height: 10),
                  LinearProgressIndicator(
                    value: total == 0 ? 0 : _score / total,
                    minHeight: 10,
                  ),
                  const SizedBox(height: 12),
                  Text('Best Recorded Score: $best / $total'),
                  const SizedBox(height: 18),
                  FilledButton.icon(
                    onPressed: () => setState(() {
                      _idx = 0;
                      _score = 0;
                      _selected = null;
                      _finished = false;
                    }),
                    icon: const Icon(Icons.refresh),
                    label: const Text('Retake Quiz'),
                  ),
                ],
              ),
            ),
          ),
        ),
      );
    }

    final q = widget.questions[_idx];
    const labels = ['A', 'B', 'C', 'D'];
    return ListView(
      padding: const EdgeInsets.all(16),
      children: [
        Text(
          'Question ${_idx + 1} of ${widget.questions.length}  •  Score: $_score',
          style: const TextStyle(
            fontWeight: FontWeight.bold,
            color: Color(0xFF1976D2),
          ),
        ),
        const SizedBox(height: 10),
        Card(
          child: Padding(
            padding: const EdgeInsets.all(16),
            child: Text(
              q.question,
              style: const TextStyle(fontSize: 16, fontWeight: FontWeight.bold),
            ),
          ),
        ),
        const SizedBox(height: 10),
        ...List.generate(q.options.length, (i) {
          Color? bg;
          if (_selected != null) {
            if (i == q.correctIndex) {
              bg = Colors.green.shade50;
            } else if (i == _selected) {
              bg = Colors.red.shade50;
            }
          }
          return Card(
            color: bg,
            margin: const EdgeInsets.only(bottom: 10),
            child: ListTile(
              title: Text('${labels[i]}. ${q.options[i]}'),
              onTap: _selected != null
                  ? null
                  : () {
                      setState(() {
                        _selected = i;
                        if (i == q.correctIndex) _score++;
                      });
                    },
            ),
          );
        }),
        if (_selected != null) ...[
          Container(
            padding: const EdgeInsets.all(12),
            decoration: BoxDecoration(
              color: const Color(0xFFE3F2FD),
              borderRadius: BorderRadius.circular(12),
            ),
            child: Text(
              q.explanation,
              style: const TextStyle(color: Color(0xFF0D47A1)),
            ),
          ),
          const SizedBox(height: 12),
          FilledButton(
            onPressed: () async {
              if (_idx + 1 < widget.questions.length) {
                setState(() {
                  _idx++;
                  _selected = null;
                });
              } else {
                final best = _score > widget.bestScore
                    ? _score
                    : widget.bestScore;
                await widget.onCompleted(_score, best);
                setState(() => _finished = true);
              }
            },
            child: Text(
              _idx + 1 < widget.questions.length
                  ? 'Next Question →'
                  : 'View Final Score →',
            ),
          ),
        ],
      ],
    );
  }
}

class RiskAssessmentScreen extends StatefulWidget {
  const RiskAssessmentScreen({super.key});

  @override
  State<RiskAssessmentScreen> createState() => _RiskAssessmentScreenState();
}

class _RiskAssessmentScreenState extends State<RiskAssessmentScreen> {
  final List<bool> _answers = [false, false, false, false, false];
  static const _questions = [
    'Home is near a river, canal, lake, or low-lying area?',
    'Ground floor or street has flooded in past monsoons?',
    'Local drains overflow during heavy rainfall?',
    'Appliances & documents are NOT stored above flood level?',
    'No 72-hour Go-Bag or evacuation route is prepared?',
  ];

  @override
  Widget build(BuildContext context) {
    final yesCount = _answers.where((e) => e).length;
    final riskLevel = NativeBridge.assessFloodRisk(_answers);
    final Color col = riskLevel == 2
        ? Colors.red
        : (riskLevel == 1 ? Colors.orange : Colors.green);
    final String lvl = riskLevel == 2
        ? 'HIGH INDICATIVE RISK'
        : (riskLevel == 1 ? 'MODERATE INDICATIVE RISK' : 'LOW INDICATIVE RISK');

    return Scaffold(
      appBar: AppBar(title: const Text('Flood Risk Assessment')),
      body: ListView(
        padding: const EdgeInsets.all(16),
        children: [
          Container(
            padding: const EdgeInsets.all(12),
            decoration: BoxDecoration(
              color: const Color(0xFFE3F2FD),
              borderRadius: BorderRadius.circular(12),
            ),
            child: const Text(
              'Educational Self-Check Only — Not an official IMD/CWC flood forecast.',
              style: TextStyle(
                fontWeight: FontWeight.bold,
                color: Color(0xFF0D47A1),
              ),
            ),
          ),
          const SizedBox(height: 12),
          Card(
            shape: RoundedRectangleBorder(
              side: BorderSide(color: col, width: 1.5),
              borderRadius: BorderRadius.circular(16),
            ),
            child: Padding(
              padding: const EdgeInsets.all(16),
              child: Column(
                children: [
                  Text(
                    lvl,
                    style: TextStyle(
                      fontWeight: FontWeight.bold,
                      fontSize: 16,
                      color: col,
                    ),
                  ),
                  const SizedBox(height: 6),
                  Text('Indicative factors selected: $yesCount / 5'),
                ],
              ),
            ),
          ),
          const SizedBox(height: 12),
          ...List.generate(5, (i) {
            return Card(
              margin: const EdgeInsets.only(bottom: 10),
              child: SwitchListTile(
                title: Text(
                  _questions[i],
                  style: const TextStyle(fontSize: 14),
                ),
                value: _answers[i],
                onChanged: (v) => setState(() => _answers[i] = v),
              ),
            );
          }),
        ],
      ),
    );
  }
}

class SosGeneratorScreen extends StatefulWidget {
  const SosGeneratorScreen({super.key});

  @override
  State<SosGeneratorScreen> createState() => _SosGeneratorScreenState();
}

class _SosGeneratorScreenState extends State<SosGeneratorScreen> {
  final _nameCtrl = TextEditingController();
  final _locCtrl = TextEditingController();
  String _assist = 'Boat Rescue';
  static const _assists = [
    'Boat Rescue',
    'Medical Aid',
    'Food & Clean Water',
    'Trapped Indoors',
  ];

  @override
  Widget build(BuildContext context) {
    final nm = _nameCtrl.text.trim().isEmpty
        ? 'Resident'
        : _nameCtrl.text.trim();
    final lc = _locCtrl.text.trim().isEmpty
        ? 'Location not specified'
        : _locCtrl.text.trim();
    final msg =
        'FLOOD SOS: I am $nm at $lc. Assistance needed: $_assist. Please send help (112 / NDRF 1078).';

    return Scaffold(
      appBar: AppBar(title: const Text('One-Touch SOS Generator')),
      body: ListView(
        padding: const EdgeInsets.all(16),
        children: [
          TextField(
            controller: _nameCtrl,
            decoration: const InputDecoration(
              labelText: 'Your Name',
              border: OutlineInputBorder(),
            ),
            onChanged: (_) => setState(() {}),
          ),
          const SizedBox(height: 12),
          TextField(
            controller: _locCtrl,
            decoration: const InputDecoration(
              labelText: 'Manual Location / Landmark',
              border: OutlineInputBorder(),
            ),
            onChanged: (_) => setState(() {}),
          ),
          const SizedBox(height: 14),
          const Text(
            'Assistance Required:',
            style: TextStyle(fontWeight: FontWeight.bold),
          ),
          const SizedBox(height: 8),
          Wrap(
            spacing: 8,
            runSpacing: 8,
            children: _assists.map((a) {
              return ChoiceChip(
                label: Text(a),
                selected: _assist == a,
                onSelected: (_) => setState(() => _assist = a),
              );
            }).toList(),
          ),
          const SizedBox(height: 16),
          Container(
            padding: const EdgeInsets.all(14),
            decoration: BoxDecoration(
              color: Colors.red.shade50,
              borderRadius: BorderRadius.circular(14),
            ),
            child: Text(
              msg,
              style: const TextStyle(fontWeight: FontWeight.w600),
            ),
          ),
          const SizedBox(height: 16),
          Row(
            children: [
              Expanded(
                child: FilledButton.icon(
                  onPressed: () async {
                    await Clipboard.setData(ClipboardData(text: msg));
                    if (context.mounted) {
                      ScaffoldMessenger.of(context).showSnackBar(
                        const SnackBar(
                          content: Text(
                            'SOS message copied! Ready to paste in SMS/WhatsApp.',
                          ),
                        ),
                      );
                    }
                  },
                  icon: const Icon(Icons.copy),
                  label: const Text('Copy SOS'),
                ),
              ),
              const SizedBox(width: 10),
              Expanded(
                child: FilledButton.tonalIcon(
                  onPressed: () async {
                    await Clipboard.setData(const ClipboardData(text: '112'));
                    if (context.mounted) {
                      ScaffoldMessenger.of(context).showSnackBar(
                        const SnackBar(
                          content: Text(
                            '112 copied! Open your Phone Dialer to call 112 or 1078.',
                          ),
                        ),
                      );
                    }
                  },
                  icon: const Icon(Icons.phone_outlined),
                  label: const Text('Dial 112'),
                ),
              ),
            ],
          ),
        ],
      ),
    );
  }
}

class SupplyCalculatorScreen extends StatefulWidget {
  const SupplyCalculatorScreen({super.key});

  @override
  State<SupplyCalculatorScreen> createState() => _SupplyCalculatorScreenState();
}

class _SupplyCalculatorScreenState extends State<SupplyCalculatorScreen> {
  int _people = 4;
  int _days = 3;

  @override
  Widget build(BuildContext context) {
    final waterL = NativeBridge.calcWaterLiters(_people, _days);
    final foodKg = NativeBridge.calcFoodKg(_people, _days).toStringAsFixed(1);
    final ors = 2 * _people * _days;
    final torches = ((_people + 2) ~/ 3).clamp(1, 10);
    final banks = ((_people + 1) ~/ 2).clamp(1, 10);
    final firstAid = _people > 5 ? 2 : 1;

    return Scaffold(
      appBar: AppBar(title: const Text('Emergency Supply Calculator')),
      body: ListView(
        padding: const EdgeInsets.all(16),
        children: [
          _stepperCard(
            'Family Size',
            '$_people people',
            () {
              if (_people > 1) setState(() => _people--);
            },
            () {
              if (_people < 15) setState(() => _people++);
            },
          ),
          const SizedBox(height: 10),
          _stepperCard(
            'Preparedness Days',
            '$_days days',
            () {
              if (_days > 1) setState(() => _days--);
            },
            () {
              if (_days < 7) setState(() => _days++);
            },
          ),
          const SizedBox(height: 14),
          _supplyTile(
            'Clean Drinking Water',
            '$waterL Liters',
            '3 L per person / day (NDMA)',
          ),
          _supplyTile(
            'Dry / Ready-to-Eat Food',
            '$foodKg kg',
            '0.6 kg per person / day',
          ),
          _supplyTile(
            'ORS Rehydration Packets',
            '$ors Packets',
            '2 packets per person / day',
          ),
          _supplyTile(
            'Waterproof Flashlights',
            '$torches Unit(s)',
            '1 per 3 members + extra cells',
          ),
          _supplyTile(
            '10,000mAh Power Banks',
            '$banks Unit(s)',
            'Keep fully charged',
          ),
          _supplyTile(
            'First-Aid Kits',
            '$firstAid Kit(s)',
            'Include 7-day prescriptions',
          ),
        ],
      ),
    );
  }

  Widget _stepperCard(
    String title,
    String val,
    VoidCallback onMinus,
    VoidCallback onPlus,
  ) {
    return Card(
      child: ListTile(
        title: Text(title, style: const TextStyle(fontWeight: FontWeight.bold)),
        subtitle: Text(
          val,
          style: const TextStyle(
            color: Color(0xFF1976D2),
            fontWeight: FontWeight.w600,
          ),
        ),
        trailing: Row(
          mainAxisSize: MainAxisSize.min,
          children: [
            IconButton.filledTonal(
              onPressed: onMinus,
              icon: const Icon(Icons.remove),
            ),
            const SizedBox(width: 6),
            IconButton.filled(onPressed: onPlus, icon: const Icon(Icons.add)),
          ],
        ),
      ),
    );
  }

  Widget _supplyTile(String name, String qty, String note) {
    return Card(
      margin: const EdgeInsets.only(bottom: 10),
      child: ListTile(
        title: Text(name, style: const TextStyle(fontWeight: FontWeight.bold)),
        subtitle: Text(note),
        trailing: Chip(
          label: Text(
            qty,
            style: const TextStyle(
              fontWeight: FontWeight.bold,
              color: Color(0xFF0D47A1),
            ),
          ),
          backgroundColor: const Color(0xFFE3F2FD),
        ),
      ),
    );
  }
}

class FamilyPlanScreen extends StatefulWidget {
  final FamilyPlan plan;
  const FamilyPlanScreen({super.key, required this.plan});

  @override
  State<FamilyPlanScreen> createState() => _FamilyPlanScreenState();
}

class _FamilyPlanScreenState extends State<FamilyPlanScreen> {
  late final TextEditingController _contact;
  late final TextEditingController _meeting;
  late final TextEditingController _dest;
  late final TextEditingController _med;

  @override
  void initState() {
    super.initState();
    _contact = TextEditingController(text: widget.plan.emergencyContact);
    _meeting = TextEditingController(text: widget.plan.meetingPoint);
    _dest = TextEditingController(text: widget.plan.evacuationDest);
    _med = TextEditingController(text: widget.plan.medicalNote);
  }

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(title: const Text('Family Safety Plan')),
      body: ListView(
        padding: const EdgeInsets.all(16),
        children: [
          TextField(
            controller: _contact,
            decoration: const InputDecoration(
              labelText: 'Emergency Contact (Name & Phone)',
              border: OutlineInputBorder(),
            ),
          ),
          const SizedBox(height: 12),
          TextField(
            controller: _meeting,
            decoration: const InputDecoration(
              labelText: 'Family Meeting Point',
              border: OutlineInputBorder(),
            ),
          ),
          const SizedBox(height: 12),
          TextField(
            controller: _dest,
            decoration: const InputDecoration(
              labelText: 'Evacuation Destination / Shelter',
              border: OutlineInputBorder(),
            ),
          ),
          const SizedBox(height: 12),
          TextField(
            controller: _med,
            decoration: const InputDecoration(
              labelText: 'Medical / Special Needs Note',
              border: OutlineInputBorder(),
            ),
          ),
          const SizedBox(height: 18),
          FilledButton.icon(
            onPressed: () async {
              widget.plan.emergencyContact = _contact.text.trim();
              widget.plan.meetingPoint = _meeting.text.trim();
              widget.plan.evacuationDest = _dest.text.trim();
              widget.plan.medicalNote = _med.text.trim();
              await StorageService.saveFamilyPlan(widget.plan);
              if (context.mounted) {
                ScaffoldMessenger.of(context).showSnackBar(
                  const SnackBar(
                    content: Text('Family Safety Plan saved locally!'),
                  ),
                );
              }
            },
            icon: const Icon(Icons.save),
            label: const Text('Save Family Safety Plan'),
          ),
        ],
      ),
    );
  }
}

class WaterDangerScreen extends StatefulWidget {
  const WaterDangerScreen({super.key});

  @override
  State<WaterDangerScreen> createState() => _WaterDangerScreenState();
}

class _WaterDangerScreenState extends State<WaterDangerScreen> {
  int _idx = 0;
  static const _labels = ['15 cm', '30 cm', '60 cm', '120+ cm'];
  static const _ratios = [0.18, 0.36, 0.62, 0.90];
  static const _titles = [
    '15 cm (6 in) — Ankle Deep',
    '30 cm (1 ft) — Knee Deep',
    '60 cm (2 ft) — Waist Deep',
    '120+ cm (4+ ft) — Roof Alert',
  ];
  static const _warns = [
    'Fast-moving 15 cm water can knock an adult off their feet and hides open manholes.',
    'Most passenger cars lose traction, stall, and begin floating in just 30 cm of moving water.',
    '60 cm of rushing water can sweep away SUVs and pickup trucks. Never attempt to cross!',
    'Life-threatening depth! Shut off MCB/LPG, move to roof/upper floor, and signal NDRF (1078).',
  ];

  @override
  Widget build(BuildContext context) {
    final col = _idx == 3
        ? Colors.red
        : (_idx == 2 ? Colors.orange : Colors.blue);
    return Scaffold(
      appBar: AppBar(title: const Text('Floodwater Danger Awareness')),
      body: ListView(
        padding: const EdgeInsets.all(16),
        children: [
          SegmentedButton<int>(
            segments: List.generate(
              4,
              (i) => ButtonSegment(value: i, label: Text(_labels[i])),
            ),
            selected: {_idx},
            onSelectionChanged: (s) => setState(() => _idx = s.first),
          ),
          const SizedBox(height: 16),
          Card(
            child: Padding(
              padding: const EdgeInsets.all(16),
              child: Row(
                children: [
                  Container(
                    width: 96,
                    height: 150,
                    decoration: BoxDecoration(
                      color: const Color(0xFFE3F2FD),
                      borderRadius: BorderRadius.circular(14),
                      border: Border.all(color: Colors.blue.shade200),
                    ),
                    alignment: Alignment.bottomCenter,
                    child: AnimatedContainer(
                      duration: const Duration(milliseconds: 300),
                      width: 96,
                      height: 150 * _ratios[_idx],
                      decoration: BoxDecoration(
                        color: col.withValues(alpha: 0.85),
                        borderRadius: BorderRadius.circular(12),
                      ),
                      alignment: Alignment.center,
                      child: Text(
                        _labels[_idx],
                        style: const TextStyle(
                          color: Colors.white,
                          fontWeight: FontWeight.bold,
                        ),
                      ),
                    ),
                  ),
                  const SizedBox(width: 16),
                  Expanded(
                    child: Column(
                      crossAxisAlignment: CrossAxisAlignment.start,
                      children: [
                        Text(
                          _titles[_idx],
                          style: const TextStyle(
                            fontWeight: FontWeight.bold,
                            fontSize: 15,
                          ),
                        ),
                        const SizedBox(height: 8),
                        Text(
                          _warns[_idx],
                          style: TextStyle(color: Colors.grey.shade700),
                        ),
                      ],
                    ),
                  ),
                ],
              ),
            ),
          ),
        ],
      ),
    );
  }
}

class DecisionAssistantScreen extends StatefulWidget {
  const DecisionAssistantScreen({super.key});

  @override
  State<DecisionAssistantScreen> createState() =>
      _DecisionAssistantScreenState();
}

class _DecisionAssistantScreenState extends State<DecisionAssistantScreen> {
  int _idx = 0;
  static const _sits = [
    'Water entering home',
    'Trapped on upper floor',
    'Driving near flooded road',
    'Downed wire in water',
    'Water has receded',
    'Heavy rain alert',
  ];
  static const _avoid = [
    'AVOID: Touching wet switches or walking barefoot in floodwater.',
    'AVOID: Hiding in closed attics or jumping into fast currents.',
    'AVOID: Driving fast through water or following trucks across.',
    'AVOID: Touching poles, fences, or metal gates near water.',
    'AVOID: Turning on MCB before inspection or eating wet food.',
    'AVOID: Waiting until nightfall to move elders or vehicles.',
  ];

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(title: const Text('Smart Decision Assistant')),
      body: ListView(
        padding: const EdgeInsets.all(16),
        children: [
          Wrap(
            spacing: 8,
            runSpacing: 8,
            children: List.generate(_sits.length, (i) {
              return ChoiceChip(
                label: Text(_sits[i]),
                selected: _idx == i,
                onSelected: (_) => setState(() => _idx = i),
              );
            }),
          ),
          const SizedBox(height: 16),
          Container(
            padding: const EdgeInsets.all(16),
            decoration: BoxDecoration(
              color: Colors.green.shade50,
              borderRadius: BorderRadius.circular(14),
            ),
            child: Column(
              crossAxisAlignment: CrossAxisAlignment.start,
              children: [
                const Text(
                  'DO THIS NOW:',
                  style: TextStyle(
                    fontWeight: FontWeight.bold,
                    color: Colors.green,
                  ),
                ),
                const SizedBox(height: 8),
                Text(NativeBridge.decisionGuidance(_idx)),
              ],
            ),
          ),
          const SizedBox(height: 12),
          Container(
            padding: const EdgeInsets.all(14),
            decoration: BoxDecoration(
              color: Colors.red.shade50,
              borderRadius: BorderRadius.circular(14),
            ),
            child: Text(
              _avoid[_idx],
              style: TextStyle(
                fontWeight: FontWeight.bold,
                color: Colors.red.shade700,
              ),
            ),
          ),
        ],
      ),
    );
  }
}

class AboutScreen extends StatelessWidget {
  final VoidCallback? onResetData;
  const AboutScreen({super.key, this.onResetData});

  @override
  Widget build(BuildContext context) {
    const rows = [
      ('Student Name', 'BALAGOWTHAM G'),
      ('Register Number', '2526J0818'),
      ('Department', 'IT'),
      ('Class', 'II A'),
      ('Domain', 'Disaster Management'),
      ('Topic', 'Flood Preparation'),
      ('Frontend', 'Flutter & Dart (Material 3)'),
      ('Backend & FFI', 'C++17 via Dart FFI / Android NDK'),
    ];
    return Scaffold(
      appBar: AppBar(title: const Text('About Flooda')),
      body: ListView(
        padding: const EdgeInsets.all(16),
        children: [
          Card(
            child: Padding(
              padding: const EdgeInsets.all(16),
              child: Column(
                crossAxisAlignment: CrossAxisAlignment.start,
                children: [
                  const Text(
                    'Flooda — College Project',
                    style: TextStyle(
                      fontSize: 18,
                      fontWeight: FontWeight.bold,
                      color: Color(0xFF1976D2),
                    ),
                  ),
                  const Divider(height: 24),
                  ...rows.map(
                    (r) => Padding(
                      padding: const EdgeInsets.symmetric(vertical: 6),
                      child: Row(
                        children: [
                          SizedBox(
                            width: 130,
                            child: Text(
                              r.$1,
                              style: TextStyle(
                                color: Colors.grey.shade600,
                                fontWeight: FontWeight.w600,
                              ),
                            ),
                          ),
                          Expanded(
                            child: Text(
                              r.$2,
                              style: const TextStyle(
                                fontWeight: FontWeight.w600,
                              ),
                            ),
                          ),
                        ],
                      ),
                    ),
                  ),
                ],
              ),
            ),
          ),
          const SizedBox(height: 12),
          Card(
            child: Padding(
              padding: const EdgeInsets.all(16),
              child: Column(
                crossAxisAlignment: CrossAxisAlignment.start,
                children: [
                  const Text(
                    'Privacy & Offline Storage',
                    style: TextStyle(fontWeight: FontWeight.bold, fontSize: 15),
                  ),
                  const SizedBox(height: 6),
                  const Text(
                    'All checklists, quiz scores, and family safety plans are stored locally on your device. Flooda provides educational preparedness guidance and does not replace official emergency warnings.',
                    style: TextStyle(fontSize: 13),
                  ),
                  const SizedBox(height: 12),
                  OutlinedButton.icon(
                    onPressed: () async {
                      await StorageService.resetAllData();
                      onResetData?.call();
                      if (context.mounted) {
                        ScaffoldMessenger.of(context).showSnackBar(
                          const SnackBar(
                            content: Text(
                              'All locally saved data has been reset.',
                            ),
                          ),
                        );
                      }
                    },
                    icon: const Icon(Icons.delete_outline, color: Colors.red),
                    label: const Text(
                      'Reset Locally Saved Data',
                      style: TextStyle(color: Colors.red),
                    ),
                  ),
                ],
              ),
            ),
          ),
        ],
      ),
    );
  }
}
